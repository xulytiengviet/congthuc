'use strict'
const symbols={alpha:'α',beta:'β',gamma:'γ',lambda:'λ',theta:'θ',mu:'μ',rho:'ρ',sigma:'σ',omega:'ω',Delta:'Δ',pi:'π',pm:'±',times:'×',cdot:'·',int:'∫',sum:'∑',infty:'∞',to:'→',rightarrow:'→',rightleftharpoons:'⇌',approx:'≈',le:'≤',ge:'≥',partial:'∂',sin:'sin',cos:'cos',log:'log',ln:'ln'}
function parse(source,chem=false){
  if(!source.trim()||source.length>500) throw Error('Nhập từ 1 đến 500 ký tự.')
  let s=source.trim().replace(/[\n\r\t]/g,' ')
  if(chem) s=s.replaceAll('<=>','⇌').replaceAll('->','→').replace(/([A-Za-z)\]])(\d+)/g,'$1_{$2}')
  let i=0
  function atom(depth){
    if(depth>24) throw Error('Quá nhiều cấp lồng nhau.')
    const c=s[i++]
    if(!c||'}^_'.includes(c)) throw Error('Thiếu đối số tại vị trí '+i)
    if(c==='{') return row(depth+1)
    if(c!=='\\') return c
    const cmd=s.slice(i).match(/^[A-Za-z]+/)?.[0]||''
    i+=cmd.length
    if(cmd==='frac') return {frac:[atom(depth+1),atom(depth+1)]}
    if(cmd==='sqrt') return {root:atom(depth+1)}
    if(Object.hasOwn(symbols,cmd)) return symbols[cmd]
    throw Error('Chưa hỗ trợ lệnh \\'+cmd)
  }
  function row(depth){
    const list=[]
    while(i<s.length&&s[i]!=='}'){
      let base=atom(depth),sup,sub
      while(s[i]==='^'||s[i]==='_'){
        const up=s[i++]==='^'
        if(up?sup:sub) throw Error('Trùng chỉ số.')
        if(up) sup=atom(depth+1)
        else sub=atom(depth+1)
      }
      list.push(sup||sub?{base,sup,sub}:base)
    }
    if(depth&&s[i++]!=='}') throw Error('Thiếu dấu }')
    if(!list.length) throw Error('Nhóm rỗng.')
    return list
  }
  const result=row(0)
  if(i!==s.length) throw Error('Thừa dấu }')
  return result
}
function wordXML(tree, upright=false){
  const tag=(name,x)=>'<m:'+name+'>'+x+'</m:'+name+'>'
  function render(n){
    if(typeof n==='string') return tag('r',(upright?'<m:rPr><m:nor/></m:rPr>':'')+'<m:t xml:space="preserve">'+n.replaceAll('&','&amp;').replaceAll('<','&lt;').replaceAll('>','&gt;')+'</m:t>')
    if(Array.isArray(n))return n.map(render).join('')
    if(n.frac)return tag('f',tag('num',render(n.frac[0]))+tag('den',render(n.frac[1])))
    if(n.root)return tag('rad','<m:radPr><m:degHide m:val="1"/></m:radPr><m:deg/>'+tag('e',render(n.root)))
    return tag(n.sub?n.sup?'sSubSup':'sSub':'sSup',tag('e',render(n.base))+(n.sub?tag('sub',render(n.sub)):'')+(n.sup?tag('sup',render(n.sup)):''))
  }
  return '<pkg:package xmlns:pkg="http://schemas.microsoft.com/office/2006/xmlPackage"><pkg:part pkg:name="/_rels/.rels" pkg:contentType="application/vnd.openxmlformats-package.relationships+xml"><pkg:xmlData><Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships"><Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument" Target="word/document.xml"/></Relationships></pkg:xmlData></pkg:part><pkg:part pkg:name="/word/document.xml" pkg:contentType="application/vnd.openxmlformats-officedocument.wordprocessingml.document.main+xml"><pkg:xmlData><w:document xmlns:w="http://schemas.openxmlformats.org/wordprocessingml/2006/main" xmlns:m="http://schemas.openxmlformats.org/officeDocument/2006/math"><w:body><w:p>'+tag('oMath',render(tree))+'</w:p></w:body></w:document></pkg:xmlData></pkg:part></pkg:package>'
}
// Each box carries its width, ascent, descent and baseline-relative paint operation.
function paint(canvas,tree,upright){
  const ctx=canvas.getContext('2d')
  function box(n,z){
    if(!n)return {w:0,a:0,d:0,draw(){}}
    if(typeof n==='string'){
      const font=(!upright&&/[a-zA-Zα-ω]/.test(n)?'italic ':'')+z+'px "Cambria Math","Times New Roman",serif'
      ctx.font=font
      const w=ctx.measureText(n).width+z*.035
      return {w,a:z*.85,d:z*.28,draw(x,y){ctx.font=font;ctx.fillText(n,x,y)}}
    }
    if(Array.isArray(n)){
      const b=n.map(t=>box(t,z))
      return {w:b.reduce((v,t)=>v+t.w,0),a:Math.max(...b.map(t=>t.a)),d:Math.max(...b.map(t=>t.d)),draw(x,y){for(const t of b){t.draw(x,y);x+=t.w}}}
    }
    if(n.frac){
      const [p,q]=n.frac.map(t=>box(t,z*.89)),w=Math.max(p.w,q.w)+z*.32
      return {w,a:p.a+p.d+z*.36,d:q.a+q.d-z*.12,draw(x,y){
        p.draw(x+(w-p.w)/2,y-z*.36-p.d)
        q.draw(x+(w-q.w)/2,y-z*.12+q.a)
        ctx.fillRect(x,y-z*.25,w,z*.046)
      }}
    }
    if(n.root){
      const b=box(n.root,z),a=b.a+.13*z
      return {w:b.w+z*.72,a,d:b.d,draw(x,y){
        b.draw(x+z*.65,y)
        ctx.beginPath();ctx.moveTo(x,y-z*.22);ctx.lineTo(x+.15*z,y-z*.28)
        ctx.lineTo(x+.32*z,y+b.d*.6);ctx.lineTo(x+.58*z,y-a)
        ctx.lineTo(x+.7*z+b.w,y-a);ctx.lineWidth=.05*z;ctx.stroke()
      }}
    }
    const b=box(n.base,z),p=box(n.sup,z*.68),q=box(n.sub,z*.68)
    const hi=b.a*.65+p.d,lo=Math.max(z*.31,b.d*.8)
    return {w:b.w+Math.max(p.w,q.w),a:Math.max(b.a,hi+p.a),d:Math.max(b.d,lo+q.d),draw(x,y){
      b.draw(x,y);p.draw(x+b.w,y-hi);q.draw(x+b.w,y+lo)
    }}
  }
  const b=box(tree,30)
  if(b.w>3900||b.a+b.d>950) throw Error('Biểu thức quá lớn. Hãy tách thành nhiều dòng riêng.')
  canvas.width=Math.ceil(b.w+24)*3
  canvas.height=Math.ceil(b.a+b.d+24)*3
  canvas.style.width=canvas.width/3+'px'
  ctx.scale(3,3);ctx.fillStyle=ctx.strokeStyle='#102850'
  b.draw(12,b.a+12)
}
