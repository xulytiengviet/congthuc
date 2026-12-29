const https=require('node:https')
const fs=require('node:fs')
const path=require('node:path')
const certs=require('office-addin-dev-certs')
const files=new Set('index.html pane.html demo.html style.css app.js engine.js icon.png local.xml'.split(' '))
const mime={html:'text/html; charset=utf-8',js:'text/javascript; charset=utf-8',css:'text/css',png:'image/png',xml:'application/xml'}
async function start(){
  const options=await certs.getHttpsServerOptions()
  https.createServer(options,(req,res)=>{
    const file=req.url.slice(1).split('?')[0]||'index.html'
    if(!files.has(file)){res.writeHead(404);res.end();return}
    const body=fs.readFileSync(path.join(__dirname,file))
    res.writeHead(200,{'Content-Type':mime[file.split('.').pop()],'Cache-Control':'no-store'})
    res.end(file==='index.html'?body.toString().replaceAll('manifest.xml','local.xml').replaceAll('https://xulytiengviet.github.io/congthuc/','https://localhost:3434/'):body)
  }).listen(3434,'localhost',()=>console.log('Ready: https://localhost:3434/'))
}
start().catch(e=>{console.error(e);process.exitCode=1})
