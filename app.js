'use strict'
const samples=[
  ['Toán', 'Nghiệm bậc hai', 'x_{1,2} = \\frac{−b ± \\sqrt{b^2 − 4ac}}{2a}'],
  ['Toán','Pythagore','a^2 + b^2 = c^2'],
  ['Toán','Tích phân','∫_0^1 x^2 dx = \\frac{1}{3}'],
  ['Toán','Cấp số cộng','S_n = \\frac{n(a_1 + a_n)}{2}'],
  ['Toán','Phân phối chuẩn','f(x) = \\frac{1}{σ\\sqrt{2π}} e^{−\\frac{(x−μ)^2}{2σ^2}}'],
  ['Toán','Đạo hàm','\\frac{d}{dx} x^n = nx^{n−1}'],
  ['Lý','Động năng','E_k = \\frac{1}{2}mv^2'],
  ['Lý','Định luật Ohm','I = \\frac{U}{R}'],
  ['Lý','Lực hấp dẫn','F = G\\frac{m_1 m_2}{r^2}'],
  ['Lý','Sóng cơ','v = λf'],
  ['Lý','Khí lý tưởng','pV = nRT'],
  ['Lý','Năng lượng nghỉ','E_0 = mc^2'],
  ['Hóa','Tạo nước','2H2 + O2 -> 2H2O'],
  ['Hóa','Nhóm lồng nhau','K4[Fe(CN)6]'],
  ['Hóa','Ion sunfat','SO4^{2−}'],
  ['Hóa','Muối ngậm nước','CuSO4·5H2O'],
  ['Hóa','Cân bằng amoniac','N2 + 3H2 <=> 2NH3'],
  ['Hóa','Ion hóa axit','CH3COOH ⇌ CH3COO^{−} + H^{+}'],
  ['Sinh','Hardy–Weinberg','p^2 + 2pq + q^2 = 1'],
  ['Sinh','Tần số alen','p = \\frac{2N_{AA} + N_{Aa}}{2N}'],
  ['Sinh','Quang hợp','6CO_2 + 6H_2O → C_6H_{12}O_6 + 6O_2'],
  ['Sinh','Hô hấp tế bào','C_6H_{12}O_6 + 6O_2 → 6CO_2 + 6H_2O'],
  ['Sinh','Mật độ quần thể','D = \\frac{N}{S}'],
  ['Sinh','Hiệu suất sinh thái','H = \\frac{E_{n+1}}{E_n} × 100%'],
  ['Địa lý','Tọa độ DMS → độ thập phân','θ = k(D + \\frac{M}{60} + \\frac{S}{3600})'],
  ['Địa lý','Khoảng cách phẳng','d = \\sqrt{(x_2 − x_1)^2 + (y_2 − y_1)^2}'],
  ['Địa lý','Tỷ lệ xích 1 : N','N = \\frac{D}{d}'],
  ['Địa lý','Khoảng cách thực','D_{km} = \\frac{d_{cm} × N}{100000}'],
  ['Địa lý','Nhiệt độ trung bình','T_{tb} = \\frac{T_1 + ... + T_n}{n}'],
  ['Địa lý','Biên độ nhiệt','A = T_{max} − T_{min}']
]
const geoHints=[
  ['Nhập độ, phút, giây và k. Bắc/Đông dùng 1, Nam/Tây dùng -1. Vĩ độ tối đa 90°, kinh độ tối đa 180°.','10 15 30 1'],
  ['Nhập x₁ y₁ x₂ y₂ theo mét trong cùng hệ tọa độ phẳng. Không dùng kinh, vĩ độ.','500000 1100000 503000 1104000'],
  ['Nhập chiều dài thực D và chiều dài trên bản đồ d, cùng đơn vị.','200000 4'],
  ['Nhập chiều dài trên bản đồ (cm) và mẫu số N của tỷ lệ 1 : N.','4 50000'],
  ['Nhập các nhiệt độ (°C) cách đều theo thời gian. Mỗi giá trị có cùng trọng số.','24 26 28 30'],
  ['Nhập các nhiệt độ (°C) trong cùng kỳ. Tính hiệu lớn nhất và nhỏ nhất.','22 25 32 29']
]
function geoResult(i,text){
  const parts=text.trim().split(/[\s;]+/)
  if(parts.some(t=>!/^[-+]?\d+(?:[.,]\d+)?$/.test(t)))throw Error('Dùng số cách nhau bằng khoảng trắng.')
  const v=parts.map(t=>Number(t.replace(',','.')))
  const [a,b,c,k]=v
  if(v.some(n=>!Number.isFinite(n))||(i<4?v.length!==(i<2?4:2):v.length<2))throw Error('Kiểm tra số lượng và giá trị đầu vào.')
  let result,unit='',prefix=''
  if(i===0){
    if(!Number.isInteger(a)||a<0||!Number.isInteger(b)||b<0||b>=60||c<0||c>=60||![1,-1].includes(k)||a+b/60+c/3600>180)throw Error('Kiểm tra độ, phút, giây và dấu k.')
    result=k*(a+b/60+c/3600);unit='°'
  }else if(i===1){result=Math.hypot(c-a,k-b);unit=' m'}
  else if(i===2||i===3){
    if(a<=0||b<=0)throw Error('Độ dài và mẫu số phải dương.')
    if(i===2){result=a/b;prefix='1 : '}
    else {result=a*b/100000;unit=' km'}
  }else{
    if(Math.min(...v)<-273.15)throw Error('Nhiệt độ dưới độ không tuyệt đối.')
    result=i===4?v.reduce((s,n)=>s+n,0)/v.length:Math.max(...v)-Math.min(...v)
    unit=' °C'
  }
  if(!Number.isFinite(result))throw Error('Vượt giới hạn tính toán.')
  return prefix+Number(result.toPrecision(10)).toString().replace('.',',')+unit
}
const el=id=>document.getElementById(id)
const input=el('src'),canvas=el('output'),msg=el('msg')
let subject,tree,host
function render(){
  msg.textContent=''
  const idx=samples.filter(row=>row[0]==='Địa lý').findIndex(row=>row[2]===input.value)
  el('geo').hidden=subject!=='Địa lý'||idx<0
  if(!el('geo').hidden){
    const [hint,values]=geoHints[idx]
    el('geoHint').textContent=hint
    const box=el('geoValues')
    box.value=values
    box.oninput=()=>{
      try{el('geoOut').textContent=geoResult(idx,box.value)}
      catch(e){el('geoOut').textContent=e.message}
    }
    box.oninput()
  }
  try{
    tree=parse(input.value,subject==='Hóa')
    paint(canvas,tree,subject==='Hóa')
    canvas.setAttribute('aria-label',input.value)
  }catch(e){tree=null;msg.textContent=e.message}
  canvas.hidden=!tree
  for(const b of document.querySelectorAll('[data-valid]'))b.disabled=!tree
}
function choose(type,value){
  subject=type
  for(const b of el('tabs').children)b.setAttribute('aria-pressed',b.textContent===type)
  const bank=samples.filter(s=>s[0]===type)
  el('bank').replaceChildren(new Option('Chọn công thức mẫu…',''),...bank.map(s=>new Option(s[1],s[2])))
  input.value=value??bank[0][2]
  el('bank').value=value?'':input.value
  el('keys').replaceChildren()
  const chars={Toán:'± π ∫ ∑ ∞ ≤ ≥',Lý:'Δ λ Ω μ ρ θ ω',Hóa:'→ ⇌ · ↑ ↓ ^{2+} ^{−}',Sinh:'× → % ♂ ♀ α β','Địa lý':'° ′ ″ Δ φ λ ×'}
  for(const code of ['\\frac{a}{b}','\\sqrt{x}','^{2}','_{n}',...chars[type].split(' ')]){
    const b=document.createElement('button')
    b.textContent=({'\\frac{a}{b}':'a/b','\\sqrt{x}':'√x','^{2}':'x²','_{n}':'xₙ'})[code]||code
    b.onclick=()=>{
      const selection=input.value.slice(input.selectionStart,input.selectionEnd)
      const text=selection?code.replace('{a}','{'+selection+'}').replace('{x}','{'+selection+'}'):code
      input.setRangeText(text,input.selectionStart,input.selectionEnd,'end');input.focus();input.oninput()
    }
    el('keys').append(b)
  }
  render()
}
for(const type of new Set(samples.map(s=>s[0]))){
  const b=document.createElement('button');b.textContent=type;b.onclick=()=>choose(type);el('tabs').append(b)
}
el('bank').onchange=e=>{if(e.target.value){input.value=e.target.value;render()}}
input.oninput=()=>{el('bank').value='';render()}
choose('Toán')
function download(url,name){
  const a=document.createElement('a');a.href=url;a.download=name;a.click()
}
el('png').onclick=()=>download(canvas.toDataURL(),'CongThuc.png')
el('save').onclick=()=>download('data:application/json;charset=utf-8,'+encodeURIComponent(JSON.stringify([subject,input.value])),'CongThuc.json')
el('openButton').onclick=()=>el('open').click()
el('open').onchange=async e=>{
  const file=e.target.files[0]
  if(!file)return
  try{
    if(file.size>8192)throw Error()
    const pair=JSON.parse(await file.text())
    if(!Array.isArray(pair)||!samples.some(s=>s[0]===pair[0])||typeof pair[1]!=='string')throw Error()
    choose(...pair)
  }catch{msg.textContent='Hãy chọn tệp JSON đã lưu từ Công Thức.'}
  e.target.value=''
}
el('copy').onclick=async()=>{
  try{await navigator.clipboard.writeText(input.value);msg.textContent='Đã sao chép mã.'}
  catch{input.select();msg.textContent='Nhấn Ctrl+C để sao chép.'}
}
function writeSelection(data,options){
  return new Promise((ok,fail)=>Office.context.document.setSelectedDataAsync(data,options,r=>
    r.status===Office.AsyncResultStatus.Succeeded?ok():fail(Error(r.error.message))))
}
async function insert(){
  if(!tree||!host)return
  const image=canvas.toDataURL().split(',')[1]
  const width=Math.min(440,canvas.width/4),height=width*canvas.height/canvas.width
  if(host==='Word'&&!el('image').checked)
    return writeSelection(wordXML(tree,subject==='Hóa'),{coercionType:Office.CoercionType.Ooxml})
  if(host==='Excel'){
    if(!Office.context.requirements.isSetSupported('ExcelApi','1.9'))throw Error('Cần ExcelApi 1.9. Hãy tải PNG.')
    return Excel.run(async ctx=>{
      const cell=ctx.workbook.getActiveCell()
      cell.load('left,top')
      await ctx.sync()
      const shape=cell.worksheet.shapes.addImage(image)
      shape.left=cell.left;shape.top=cell.top;shape.width=width;shape.height=height
      await ctx.sync()
    })
  }
  return writeSelection(image,{coercionType:Office.CoercionType.Image,imageWidth:width,imageHeight:height})
}
el('insert').onclick=async()=>{
  const b=el('insert');b.disabled=true
  try{await insert();msg.textContent='Đã chèn vào '+host+'.'}
  catch(e){msg.textContent='Chèn thất bại. '+e.message+' Có thể tải PNG để chèn thủ công.'}
  finally{b.disabled=!tree}
}
if(window.Office)Office.onReady(info=>{
  if(!['Word','PowerPoint','Excel'].includes(info.host))return
  host=info.host
  el('insert').hidden=false
  el('insert').textContent='Chèn vào '+host
  el('fallback').hidden=host!=='Word'
  el('mode').textContent=host
})
