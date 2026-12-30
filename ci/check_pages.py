"""Verify the public web project and observe its response using normal HTTPS requests."""
from pathlib import Path
import hashlib,json,sys,time,urllib.request,urllib.error
from html.parser import HTMLParser
from urllib.parse import urlparse

from offline import build,target
assert target.read_text(encoding="utf8").encode()==build(), "Run python ci/offline.py"
root=Path(__file__).resolve().parents[1]
base='https://xulytiengviet.github.io/congthuc/'
token='google052c9bd24ad20cdb.html'
names=(root/'ci/web-files.txt').read_text().splitlines()
expected={target.name,'.nojekyll','LICENSE','app.js','demo.html','engine.js','icon.png','index.html','manifest.xml','pane.html','sitemap.xml','style.css',token}
assert set(names)==expected and len(names)==len(expected)
assert (root/token).read_bytes()==('google-site-verification: '+token).encode()
class Web(HTMLParser):
    def handle_starttag(self,tag,attrs):
        attrs=dict(attrs)
        if tag=='meta': assert attrs.get('http-equiv','').lower()!='refresh'
        assert tag not in ('object','embed','form')
        for key in ('href','src','action'):
            if key not in attrs: continue
            v=attrs[key]
            u=urlparse(v)
            if u.scheme or u.netloc:
                assert v in ('https://github.com/xulytiengviet/congthuc/releases/download/v1.0.0-rc.3/CongThucSTEM-Setup.exe','https://github.com/xulytiengviet/congthuc/releases/tag/v1.0.0-rc.3',base,base+'demo.html','https://github.com/xulytiengviet/congthuc/issues','https://appsforoffice.microsoft.com/lib/1/hosted/office.js'),v
            else: assert u.path=='' or u.path in expected,v
for name in ('index.html','demo.html','pane.html'):
    Web().feed((root/name).read_text(encoding='utf8'))
print('Verified web allowlist and Google token.')
if '--live' not in sys.argv: sys.exit()
class NoRedirect(urllib.request.HTTPRedirectHandler):
    def redirect_request(self,*a,**k): return None
opener=urllib.request.build_opener(NoRedirect)
def check():
    records={}
    for name in [token,target.name,'index.html','demo.html','app.js','engine.js','style.css','manifest.xml','pane.html','sitemap.xml','icon.png']:
        url=base+('' if name=='index.html' else name)
        with opener.open(url,timeout=15) as r:
            data=r.read()
            if r.status!=200 or data!=(root/name).read_bytes(): raise ValueError('Content or status mismatch: '+url)
            records[name]=dict(status=r.status,sha256=hashlib.sha256(data).hexdigest(),bytes=len(data))
    for name in ['CongThucSTEM-Setup.exe','windows/setup.c','release-rc2.json']:
        try:
            with opener.open(urllib.request.Request(base+name,method='HEAD'),timeout=15) as r:
                raise ValueError('Unexpected public URL: '+name)
        except urllib.error.HTTPError as e:
            if e.code!=404: raise
            records[name]={'status':404}
    return records
for attempt in range(10):
    try:
        result=check()
        break
    except (ValueError,OSError) as e:
        print(e,flush=True)
        if attempt==9: raise
        time.sleep(15)
print(json.dumps(result))
Path('pages-check.json').write_text(json.dumps({'base':base,'checks':result},indent=2))
