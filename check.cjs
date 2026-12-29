const fs=require('node:fs')
const assert=require('node:assert/strict')
const vm=require('node:vm')
const elements={}
const element=id=>elements[id]??={
  children:[],style:{},append(e){this.children.push(e)},replaceChildren(...args){this.children=args},
  setAttribute(){},getContext(){return {measureText(){return {width:15}},scale(){},fillText(){},fillRect(){},beginPath(){},moveTo(){},lineTo(){},stroke(){}}},
  toDataURL(){return 'data:image/png;base64,TEST'}
}
const context=vm.createContext({document:{getElementById:element,createElement:()=>element(Symbol()),querySelectorAll:()=>[]},Option:class{},window:{},assert,console,Office:{CoercionType:{Ooxml:'xml',Image:'image'},AsyncResultStatus:{Succeeded:'ok'},context:{requirements:{isSetSupported:()=>true},document:{setSelectedDataAsync(data,options,cb){context.result=options.coercionType;cb({status:'ok'})}}}},Excel:{run:f=>f({sync:async()=>{},workbook:{getActiveCell:()=>({load(){},left:0,top:0,worksheet:{shapes:{addImage(data){context.result=data;return {}}}}})}})}})
for(const file of ['engine.js','app.js'])vm.runInContext(fs.readFileSync(file,'utf8'),context)
async function checks(){
  assert.equal(samples.length,24)
  for(const [type,name,code] of samples){
    choose(type,code)
    assert.ok(tree,name)
    console.log(wordXML(tree,type==='Hóa'))
  }
  assert.equal(JSON.stringify(parse('2Ca(OH)2',true)),'["2","C","a","(","O","H",{"base":")","sub":["2"]}]')
  for(const bad of ['','x^','x^{','x_1_2','\\bad','a}']) assert.throws(()=>parse(bad))
  for(const [h,expected] of [["Word","xml"],["PowerPoint","image"],["Excel","TEST"]]){host=h;await insert();assert.equal(result,expected)}
}
vm.runInContext('('+checks.toString()+')()',context).catch(e=>{console.error(e);process.exitCode=1})
