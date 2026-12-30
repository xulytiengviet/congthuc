const fs=require('fs'), vm=require('vm'), {createCanvas}=require('@napi-rs/canvas')
const out='windows/out/'
fs.mkdirSync(out,{recursive:true})
const read=p=>fs.readFileSync(p,'utf8')
const {samples,parse,wordXML,paint}=vm.runInNewContext(read('engine.js')+'\n'+read('app.js').split('const el=')[0]+'\n;({samples,parse,wordXML,paint})')
let ribbon='<customUI xmlns="http://schemas.microsoft.com/office/2006/01/customui"><ribbon><tabs><tab id="ctSTEM" label="Công Thức STEM">'
ribbon+='<group id="ctTools" label="Soạn thảo"><button id="ctEdit" label="Soạn công thức" imageMso="EquationInsert" size="large" onAction="OpenEditor"/><button id="ctInfo" label="Hướng dẫn" imageMso="Help" onAction="AboutStem"/></group>'
let callbacks=[]
for(const [i,[subject,title,code]] of samples.entries()){
  const chem=subject==='Hóa',tree=parse(code,chem),canvas=createCanvas(1,1)
  canvas.style={}
  paint(canvas,tree,chem)
  const id='ct'+i
  fs.writeFileSync(out+id+'.png',canvas.toBuffer('image/png'))
  fs.writeFileSync(out+id+'.xml',wordXML(tree,chem))
  if(i%6===0)ribbon+='<group id="g'+i+'" label="'+['Toán học','Vật lý','Hóa học','Sinh học'][i/6]+'">'
  ribbon+='<button id="'+id+'" label="'+title+'" screentip="'+code.replaceAll('&','&amp;').replaceAll('<','&lt;')+'" onAction="Stem'+i+'"/>'
  if(i%6===5)ribbon+='</group>'
  callbacks.push('{L"Stem'+i+'",'+Math.round(canvas.width/4)+','+Math.round(canvas.height/4)+'}')
}
ribbon+='</tab></tabs></ribbon></customUI>'
fs.writeFileSync(out+'ribbon.xml',ribbon)
fs.writeFileSync(out+'samples.h','static const struct {const WCHAR *name; int w,h;} samples[]={\n'+callbacks.join(',\n')+'\n};\n')
for(const name of ['demo.html','engine.js','app.js','style.css'])fs.copyFileSync(name,out+name)
