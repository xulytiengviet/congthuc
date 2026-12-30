[CmdletBinding()]
param([switch]$Installed, [switch]$RequireSigned)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$checks = Get-Content -LiteralPath (Join-Path $root 'SHA256SUMS.txt')
$files = @()
foreach ($line in $checks) {
    if ($line -notmatch '^([A-Fa-f0-9]{64})  (CongThucSTEM-Setup\.exe|x86(_64)?\.dll)$') { throw "Invalid SHA entry" }
    $hash = $Matches[1]
    $name = $Matches[2]
    if ($name -like '*.dll') {
        if (!$Installed) { continue }
        $file = Join-Path $env:LOCALAPPDATA "LongNgo.CongThucSTEM\$name"
    } else { $file = Join-Path $root $name }
    if ((Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash -ne $hash) { throw "SHA-256 mismatch: $name" }
    $files += $file
}
if ($files.Count -ne (1 + 2*([int]($Installed.IsPresent)))) { throw 'Missing installer or library hashes' }
foreach ($file in $files) {
    $sig = Get-AuthenticodeSignature -LiteralPath $file
    Write-Host "$file | SHA256 OK | Authenticode $($sig.Status)"
    if ($RequireSigned -and ($sig.Status -ne 'Valid' -or !$sig.TimeStamperCertificate)) {
        throw "A valid time-stamped signature is required: $file"
    }
}
$status = Get-MpComputerStatus
if (!$status.AntivirusEnabled -or $status.AntivirusSignatureAge -gt 2) {
    throw 'Microsoft Defender is not active or signatures need updating.'
}
$scanner = Get-ChildItem "$env:ProgramData\Microsoft\Windows Defender\Platform\*\MpCmdRun.exe" -ErrorAction SilentlyContinue |
    Sort-Object LastWriteTime -Descending | Select-Object -First 1 -ExpandProperty FullName
if (!$scanner) { $scanner = "$env:ProgramFiles\Windows Defender\MpCmdRun.exe" }
foreach ($file in $files) {
    & $scanner -Scan -ScanType 3 -File $file -DisableRemediation
    if ($LASTEXITCODE -ne 0) { throw "Defender scan failed or detected an issue: $file ($LASTEXITCODE)" }
}
Write-Host "Defender completed. Definitions $($status.AntivirusSignatureVersion). Office integration not tested by this script."
