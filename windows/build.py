"""Run from repository root. Build tools only: ziglang 0.13.0, Node and @napi-rs/canvas 0.1.100."""
import subprocess as sp, sys, os, hashlib
from pathlib import Path
import xml.etree.ElementTree as ET
if '--pack' not in sys.argv:
    sp.run(['node','windows/assets.cjs'],check=True)
os.chdir('windows')
out=Path('out')
def sign(path):
    if '--sign' not in sys.argv:
        return
    thumb=os.environ['STEM_CERT_THUMBPRINT'].replace(' ','')
    tsa=os.environ['STEM_TIMESTAMP_URL']
    if os.name!='nt' or len(thumb)!=40 or not all(c in 'abcdefABCDEF0123456789' for c in thumb):
        raise ValueError('Windows with a code signing certificate in CurrentUser/My required')
    sp.run(['signtool.exe','sign','/sha1',thumb,'/fd','SHA256','/tr',tsa,'/td','SHA256',str(path)],check=True)
    sp.run(['signtool.exe','verify','/pa','/all','/tw',str(path)],check=True)
def cc(cpu,*args):
    sp.run([sys.executable,'-m','ziglang','cc','-target',cpu+'-windows-gnu','-Os','-s',*args],check=True)
for cpu in ['x86','x86_64']:
    if '--pack' not in sys.argv:
        cc(cpu,'-shared','addin.c','addin.def','-o','out/'+cpu+'.dll','-loleaut32','-lole32','-lshell32','-luser32','-luuid','-lcrypt32')
    sign(out/(cpu+".dll"))
    if os.name=='nt':
        exports=sp.check_output(['C:/mingw64/bin/objdump.exe','-p','out/'+cpu+'.dll'],text=True) if Path('C:/mingw64/bin/objdump.exe').exists() else ''
    else:
        exports=sp.check_output(['objdump','-p','out/'+cpu+'.dll'],text=True)
    for fn in ['DllCanUnloadNow','DllGetClassObject']:
        assert any(line.endswith(' '+fn) for line in exports.splitlines()) if exports else (fn.encode()+bytes(1)) in (out/(cpu+'.dll')).read_bytes()
if '--dlls' in sys.argv: sys.exit(0)
names=['LICENSE.txt','x86.dll','x86_64.dll','demo.html','engine.js','app.js','style.css','ribbon.xml']
for i in range(30):
    names.extend([f'ct{i}.png',f'ct{i}.xml'])
    assert (out/f'ct{i}.png').read_bytes().startswith(b'\x89PNG')
    assert ET.parse(out/f'ct{i}.xml').find('.//{*}oMath') is not None
buttons=ET.parse(out/'ribbon.xml').findall('.//{*}button')
assert [b.get('onAction') for b in buttons]==['OpenEditor','CheckOffice','AboutStem']+['Stem'+str(i) for i in range(30)]
with (out/'payload.h').open('w') as f:
    for i,name in enumerate(names):
        data=(out/name).read_bytes()
        f.write('static const unsigned char data%d[]={\n'%i)
        for pos in range(0,len(data),64):
            f.write(','.join(map(str,data[pos:pos+64]))+',\n')
        f.write('};\n')
    f.write('static const struct {const WCHAR *name; const unsigned char *bytes; DWORD size;} payload[]={\n')
    for i,name in enumerate(names):
        f.write('{L"%s",data%d,sizeof(data%d)},\n'%(name,i,i))
    f.write('};\n')
exe=Path('../CongThucSTEM-Setup.exe')
cc('x86','setup.c','setup.rc','-Wl,--subsystem,windows','-o',str(exe),'-lshell32','-luser32','-ladvapi32')
sign(exe)
binary=exe.read_bytes()
assert b'asInvoker' in binary
for name in names:
    assert (out/name).read_bytes() in binary,name
digest=hashlib.sha256(binary).hexdigest()
print(len(binary),digest)
Path('../SHA256SUMS.txt').write_text(digest+'  '+exe.name+'\n'+''.join(hashlib.sha256((out/n).read_bytes()).hexdigest()+'  '+n+'\n' for n in names[1:3]))
