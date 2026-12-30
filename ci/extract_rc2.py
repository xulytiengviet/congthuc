"""Extract only exact unsigned RC2 DLLs for scanning. Never load or execute them."""
import hashlib,struct
from pathlib import Path
root=Path(__file__).resolve().parents[1]
out=root/'windows/out'
out.mkdir(parents=True,exist_ok=True)
data=(root/'CongThucSTEM-Setup.exe').read_bytes()
expected={name:digest for digest,name in (line.split() for line in (root/'SHA256SUMS.txt').read_text().splitlines())}
if hashlib.sha256(data).hexdigest()!=expected['CongThucSTEM-Setup.exe']:
    raise ValueError('Installer hash mismatch')
found=set()
pos=0
while True:
    start=data.find(b'MZ',pos)
    if start<0:break
    pos=start+2
    if start+64>len(data):continue
    pe=start+struct.unpack_from('<I',data,start+60)[0]
    if data[pe:pe+4]!=b'PE\0\0':continue
    machine,count=struct.unpack_from('<HH',data,pe+4)
    name={332:'x86.dll',34404:'x86_64.dll'}.get(machine)
    if not name or not 1<=count<=96:continue
    table=pe+24+struct.unpack_from('<H',data,pe+20)[0]
    if table+40*count>len(data):continue
    size=max(sum(struct.unpack_from('<II',data,table+i*40+16)) for i in range(count))
    dll=data[start:start+size]
    if hashlib.sha256(dll).hexdigest()==expected[name]:
        (out/name).write_bytes(dll)
        found.add(name)
if found!={'x86.dll','x86_64.dll'}:raise ValueError('Both embedded RC2 DLLs must match')
print('Matched payloads:',sorted(found))
