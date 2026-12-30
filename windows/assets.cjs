const fs=require('fs'), vm=require('vm'), {createCanvas}=require('@napi-rs/canvas')
const out='windows/out/'
fs.mkdirSync(out,{recursive:true})
const read=p=>fs.readFileSync(p,'utf8')
const {samples,parse,wordXML,paint}=vm.runInNewContext(read('engine.js')+'\n'+read('app.js').split('const el=')[0]+'\n;({samples,parse,wordXML,paint})')
let ribbon='<customUI xmlns="http://schemas.microsoft.com/office/2006/01/customui"><ribbon><tabs><tab id="ctSTEM" label="Công Thức STEM">'
ribbon+='<group id="ctTools" label="Soạn thảo"><button id="ctEdit" label="Soạn công thức" imageMso="EquationInsert" size="large" onAction="OpenEditor"/><button id="ctTest" label="Kiểm tra Office" onAction="CheckOffice"/><button id="ctInfo" label="Hướng dẫn" imageMso="Help" onAction="AboutStem"/></group>'
let callbacks=[]
for(const [i,[subject,title,code]] of samples.entries()){
  const chem=subject==='Hóa',tree=parse(code,chem),canvas=createCanvas(1,1)
  canvas.style={}
  paint(canvas,tree,chem)
  const id='ct'+i
  fs.writeFileSync(out+id+'.png',canvas.toBuffer('image/png'))
  fs.writeFileSync(out+id+'.xml',wordXML(tree,chem))
  if(i%6===0)ribbon+='<group id="g'+i+'" label="'+['Toán học','Vật lý','Hóa học','Sinh học','Địa lý'][i/6]+'">'
  ribbon+='<button id="'+id+'" label="'+title+'" screentip="'+code.replaceAll('&','&amp;').replaceAll('<','&lt;')+'" onAction="Stem'+i+'"/>'
  if(i%6===5)ribbon+='</group>'
  callbacks.push('{L"Stem'+i+'",'+Math.round(canvas.width/4)+','+Math.round(canvas.height/4)+'}')
}
ribbon+='</tab></tabs></ribbon></customUI>'
fs.writeFileSync(out+'ribbon.xml',ribbon)
fs.writeFileSync(out+'samples.h','static const struct {const WCHAR *name; int w,h;} samples[]={\n'+callbacks.join(',\n')+'\n};\n')
for(const name of ['demo.html','engine.js','app.js','style.css'])fs.copyFileSync(name,out+name)
fs.copyFileSync('LICENSE',out+'LICENSE.txt')
// Win32 icon resource. Each size is drawn on its own pixel grid.
const sizes=[16,24,32,48,64,128,256]
const entries=Buffer.alloc(6+16*sizes.length)
entries.writeUInt16LE(1,2)
entries.writeUInt16LE(sizes.length,4)
let offset=entries.length
const images=sizes.map((s,i)=>{
  const c=createCanvas(s,s),ctx=c.getContext('2d')
  ctx.scale(s/64,s/64)
  const g=ctx.createLinearGradient(0,0,56,64)
  g.addColorStop(0,'#2675fa');g.addColorStop(1,'#132bb3')
  ctx.fillStyle=g
  ctx.beginPath();ctx.roundRect(0,0,64,64,14);ctx.fill()
  ctx.fillStyle='#fff'
  ctx.beginPath()
  for(const [x,y] of [[14,12],[46,12],[46,19],[25,19],[37,32],[25,45],[46,45],[46,52],[14,52],[14,46],[27,32],[14,18]]) ctx.lineTo(x,y)
  ctx.closePath();ctx.fill()
  ctx.fillStyle='#66f4e4'
  ctx.beginPath();ctx.arc(49,32,5,0,2*Math.PI);ctx.fill()
  const png=c.toBuffer('image/png'),k=6+i*16
  entries[k]=entries[k+1]=s%256
  entries.writeUInt16LE(1,k+4);entries.writeUInt16LE(32,k+6)
  entries.writeUInt32LE(png.length,k+8);entries.writeUInt32LE(offset,k+12)
  offset+=png.length
  if(s===32)fs.writeFileSync('icon.png',png)
  return png
})
fs.writeFileSync('windows/stem.ico',Buffer.concat([entries,...images]))
