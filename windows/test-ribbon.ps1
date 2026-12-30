# Exercise the built COM class directly without changing Office or user registration.
$ErrorActionPreference = 'Stop'
Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
public class StemProbe {
  [DllImport("kernel32.dll", CharSet=CharSet.Unicode, SetLastError=true)]
  static extern IntPtr LoadLibraryW(string path);
  [DllImport("kernel32.dll", CharSet=CharSet.Ansi, ExactSpelling=true)]
  static extern IntPtr GetProcAddress(IntPtr h, string name);
  [UnmanagedFunctionPointer(CallingConvention.StdCall)]
  delegate int GetFactory(ref Guid cls, ref Guid iid, out IntPtr factory);
  [UnmanagedFunctionPointer(CallingConvention.StdCall)]
  delegate int Create(IntPtr factory, IntPtr outer, ref Guid iid, out IntPtr face);
  [UnmanagedFunctionPointer(CallingConvention.StdCall)]
  delegate int GetUI(IntPtr face, [MarshalAs(UnmanagedType.BStr)] string id, out IntPtr xml);
  static Delegate Slot(IntPtr p, int i, Type type) {
    return Marshal.GetDelegateForFunctionPointer(Marshal.ReadIntPtr(Marshal.ReadIntPtr(p),i*IntPtr.Size),type);
  }
  public static string Read(string path, string host) {
    IntPtr lib=LoadLibraryW(path);
    if(lib==IntPtr.Zero) throw new Exception("Cannot load DLL");
    GetFactory get=(GetFactory)Marshal.GetDelegateForFunctionPointer(GetProcAddress(lib,"DllGetClassObject"),typeof(GetFactory));
    Guid cls=new Guid("87A81E11-1525-4F72-8B35-44767512685B"), factory=new Guid("00000001-0000-0000-C000-000000000046"), ext=new Guid("B65AD801-ABAF-11D0-BB8B-00A0C90F2744"), rib=new Guid("000C0396-0000-0000-C000-000000000046");
    IntPtr f,addin,ui,xml;
    Marshal.ThrowExceptionForHR(get(ref cls,ref factory,out f));
    Marshal.ThrowExceptionForHR(((Create)Slot(f,3,typeof(Create)))(f,IntPtr.Zero,ref ext,out addin));
    Marshal.ThrowExceptionForHR(Marshal.QueryInterface(addin,ref rib,out ui));
    Marshal.ThrowExceptionForHR(((GetUI)Slot(ui,7,typeof(GetUI)))(ui,host,out xml));
    string result=Marshal.PtrToStringBSTR(xml);
    Marshal.FreeBSTR(xml);
    Marshal.Release(ui); Marshal.Release(addin); Marshal.Release(f);
    return result;
  }
}
'@
$name=if ([Environment]::Is64BitProcess) {'x86_64.dll'} else {'x86.dll'}
foreach ($hostId in 'Microsoft.Word.Document','Microsoft.Excel.Workbook','Microsoft.PowerPoint.Presentation') {
    $xml=[StemProbe]::Read((Join-Path $PSScriptRoot "out\$name"),$hostId)
    if ($xml -cne [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'out\ribbon.xml'))) {throw "Ribbon mismatch $hostId"}
    Write-Output "COM Ribbon OK $name $hostId"
}
