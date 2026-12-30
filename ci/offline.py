"""Build a self-contained editor with a hash-based content security policy."""
from pathlib import Path
from base64 import b64encode
from hashlib import sha256

root=Path(__file__).resolve().parents[1]
target=root/'CongThucSTEM.html'

def build():
    def read(name):
        return (root/name).read_text(encoding='utf-8')
    def digest(text):
        return "'sha256-"+b64encode(sha256(text.encode()).digest()).decode()+"'"
    html=read('demo.html').replace('trực tuyến','ngoại tuyến').replace('>Trình duyệt<','>Ngoại tuyến<')
    html=html.replace('<link rel="canonical" href="https://xulytiengviet.github.io/congthuc/demo.html">','')
    css=read('style.css')
    html=html.replace('<link rel="stylesheet" href="style.css">','<style>'+css+'</style>').replace("style-src 'self'",'style-src '+digest(css))
    hashes=[]
    for name in ['engine.js','app.js']:
        js=read(name)
        assert '</script' not in js.lower()
        hashes.append(digest(js))
        html=html.replace(f'<script src="{name}"></script>','<script>'+js+'</script>')
    return html.replace("script-src 'self'",'script-src '+' '.join(hashes)).encode()

if __name__=='__main__':
    target.write_bytes(build())
