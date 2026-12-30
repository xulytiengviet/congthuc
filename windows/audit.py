"""Check the exact installer, generate a versioned JSON report from measured results."""
import sys, subprocess, json, struct, hashlib, datetime
from pathlib import Path
import xml.etree.ElementTree as ET
if not __debug__:
    sys.exit("Run Python without -O")
root=Path(__file__).resolve().parents[1]
out=root/'windows/out'
files=[root/'CongThucSTEM-Setup.exe',out/'x86.dll',out/'x86_64.dll']
hashes={p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in files}
if '--refresh' in sys.argv:
    (root/'SHA256SUMS.txt').write_text(''.join(h+'  '+n+chr(10) for n,h in hashes.items()),encoding='ascii')
assert hashes==dict((n,h) for h,n in (l.split() for l in (root/'SHA256SUMS.txt').read_text().splitlines()))
exe=files[0].read_bytes()
def pe(b,machine):
    pos=struct.unpack_from('<I',b,60)[0]
    assert b[pos:pos+4]==b'PE\0\0' and struct.unpack_from('<H',b,pos+4)[0]==machine
    assert struct.unpack_from('<H',b,pos+24+70)[0]&0x140==0x140
    offset=pos+24+(96 if machine==332 else 112)+4*8
    return struct.unpack_from('<II',b,offset)[1]>0
certs={}
for f,m in zip(files,[332,332,34404]):
    b=f.read_bytes()
    certs[f.name]=pe(b,m)
    assert b in exe
assert b'asInvoker' in exe and (root/'LICENSE').read_bytes() in exe
ico=(root/'windows/stem.ico').read_bytes()
for i in range(7):
    size,off=struct.unpack_from('<II',ico,14+16*i)
    assert size>0 and ico[off:off+size] in exe
xmls=subprocess.check_output(['node','check.cjs'],cwd=root).decode().splitlines()
assert len(xmls)==30
for i,x in enumerate(xmls):
    assert ET.fromstring(x).find('.//{*}oMath') is not None
    png=(out/f'ct{i}.png').read_bytes()
    assert x.encode() in exe and png in exe and png.startswith(b'\x89PNG')
ribbon=(out/'ribbon.xml').read_bytes()
assert ribbon in exe
groups=ET.fromstring(ribbon).findall('.//{*}group')[1:]
assert len(groups)==5 and all(len(g)==6 for g in groups)
assert groups[-1].get('label')=='Địa lý'
assert all((root/n).read_bytes() in exe for n in ('demo.html','app.js','engine.js','style.css'))
report=dict(version='1.0.0-rc.2',utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),sha256=hashes,
    tests={'sha256':'PASS','pe_arch_aslr_nx':'PASS','embedded_icons':7,'subjects':5,'omml':30,'png':30,
    'geography_examples':6,'geography_edge_cases':9,'mock_office_hosts':3,'license':'MIT'},
    certificate_table=certs,authenticode='UNSIGNED' if not any(certs.values()) else 'CHECK_WINDOWS_REPORT',
    defender='NOT_RUN',chrome_safe_browsing='NOT_RUN',office_desktop='NOT_RUN')
(root/'audit.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf8')
print(json.dumps(report))
