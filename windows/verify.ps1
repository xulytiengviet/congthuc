[CmdletBinding()]
param([switch]$Installed,[switch]$BuildOutput,[switch]$RequireSigned,
      [ValidateSet('NotObserved','NoWarning','Warning','Blocked')][string]$Chrome='NotObserved',
      [string]$ChromeFile,[string]$ChromeUrl,[string]$ChromeVersion)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
$base=Join-Path $env:LOCALAPPDATA 'LongNgo.CongThucSTEM'
$report=[ordered]@{
  utc=[DateTime]::UtcNow.ToString('o'); files=@(); defender='NOT_RUN'; office=@()
  chrome=@{source='manual'; status='NotObserved'}; result='INCOMPLETE'
}
try {
  if ($Installed -and $BuildOutput) {throw 'Choose only one DLL source'}
  $expected=@{}
  foreach ($line in Get-Content (Join-Path $root 'SHA256SUMS.txt')) {
    if ($line -notmatch '^([A-Fa-f0-9]{64})  (CongThucSTEM-Setup\.exe|x86(_64)?\.dll)$') {throw 'Invalid SHA list'}
    if ($expected.ContainsKey($Matches[2])) {throw 'Duplicate hash'}
    $expected[$Matches[2]]=$Matches[1]
  }
  if ($expected.Count -ne 3) {throw 'Expected EXE and two DLL hashes'}
  $paths=@()
  foreach ($n in $expected.Keys) {
    if ($n -like '*.exe') {$p=Join-Path $root $n}
    elseif ($Installed) {$p=Join-Path $base $n}
    elseif ($BuildOutput) {$p=Join-Path $PSScriptRoot "out\$n"}
    else {continue}
    $hash=(Get-FileHash -Algorithm SHA256 -LiteralPath $p).Hash
    if ($hash -ne $expected[$n]) {throw "SHA-256 mismatch: $n"}
    $sig=Get-AuthenticodeSignature -LiteralPath $p
    $report.files+=@{name=$n;sha256=$hash;authenticode=[string]$sig.Status;issuer=$sig.SignerCertificate.Issuer;publisher=$sig.SignerCertificate.Subject;timestamp=[bool]$sig.TimeStamperCertificate}
    if ($RequireSigned -and ($sig.Status -ne 'Valid' -or !$sig.TimeStamperCertificate)) {throw "Invalid or missing time-stamped signature: $n"}
    $paths+=$p
  }
  if ($Chrome -ne 'NotObserved') {
    if (!$ChromeVersion -or $ChromeUrl -notmatch '^https://') {throw 'Provide ChromeVersion and HTTPS ChromeUrl'}
    if ($Chrome -eq 'NoWarning' -and (!$ChromeFile -or (Get-FileHash -LiteralPath $ChromeFile).Hash -ne $expected['CongThucSTEM-Setup.exe'])) {throw 'Downloaded EXE missing or different'}
    $report.chrome=@{source='manual';status=$Chrome;url=([uri]$ChromeUrl).GetLeftPart([UriPartial]::Path);version=$ChromeVersion}
  }
  if ($Installed) {
    foreach ($app in 'Word','Excel','PowerPoint') {
      $record=Join-Path $base "office-$app.json"
      $row=@{host=$app;status='NOT_RUN'}
      if (Test-Path $record) {
        $r=Get-Content -Raw $record | ConvertFrom-Json
        $lib=if ($r.bits -eq 64) {'x86_64.dll'} else {'x86.dll'}
        $row.status='MISMATCH'
        if ($r.host -eq $app -and $r.dll_sha256 -eq $expected[$lib] -and $r.sample -eq 24 -and $r.bits -in 32,64) {
          $row.evidence=$r
          $row.status=if ($r.passed -eq $true -and $r.before -eq 0 -and $r.after -eq 1) {'PASS'} else {'FAIL'}
        }
      }
      $report.office+=$row
    }
  }
  $status=Get-MpComputerStatus
  if (!$status.AntivirusEnabled -or !$status.AntivirusSignatureVersion -or $status.AntivirusSignatureAge -gt 2) {throw 'Defender unavailable or outdated'}
  $scanner=Get-ChildItem "$env:ProgramData\Microsoft\Windows Defender\Platform\*\MpCmdRun.exe" -ErrorAction SilentlyContinue |
    Sort-Object LastWriteTime -Descending | Select-Object -First 1 -ExpandProperty FullName
  if (!$scanner) {$scanner="$env:ProgramFiles\Windows Defender\MpCmdRun.exe"}
  $report.definitions=$status.AntivirusSignatureVersion
  $report.defender='SCAN_INCOMPLETE'
  foreach ($p in $paths) {
    & $scanner -Scan -ScanType 3 -File $p -DisableRemediation
    if ($LASTEXITCODE -ne 0) {throw "Defender returned $LASTEXITCODE for $(Split-Path $p -Leaf)"}
  }
  $report.defender='COMPLETED_EXIT_0'
  $report.result='CHECKS_COMPLETED'
  if ($Chrome -in 'Warning','Blocked') {throw 'Review Chrome warning before distribution'}
  if ($Installed -and @($report.office | Where-Object {$_.status -ne 'PASS'}).Count) {throw 'Office tests missing or unsuccessful'}
} catch {
  $report.result='FAILED_OR_INCOMPLETE'
  $report.error=$_.Exception.Message
  throw
} finally {
  $report | ConvertTo-Json -Depth 8 | Set-Content -Encoding UTF8 (Join-Path $root 'windows-report.json')
}
