from pathlib import Path
from xml.etree import ElementTree as ET
from playwright.sync_api import sync_playwright, expect

ET.parse('manifest.xml')
with sync_playwright() as pw:
    browser = pw.chromium.launch()
    p=browser.new_page()
    errors=[]
    p.on('pageerror',lambda e:errors.append(str(e)))
    p.goto(Path('index.html').resolve().as_uri())
    for width in [320,390,1280]:
        p.set_viewport_size(dict(width=width,height=850))
        assert p.evaluate('document.documentElement.scrollWidth<=innerWidth')
    p.screenshot(path='../review.png')
    p.goto(Path('demo.html').resolve().as_uri())
    p.set_viewport_size(dict(width=300,height=700))
    xmls=p.evaluate('''()=>samples.map(([t,n,s])=>{
      choose(t,s)
      if(!tree||canvas.hidden||document.documentElement.scrollWidth>innerWidth)throw Error(n)
      return wordXML(tree,t==="Hóa")
    })''')
    for x in xmls: ET.fromstring(x)
    assert len(xmls)==30 and '<m:rad>' in xmls[0] and '<m:sSubSup>' in xmls[14]
    assert p.evaluate("JSON.stringify(parse('2Ca(OH)2',true))")== '["2","C","a","(","O","H",{"base":")","sub":["2"]}]'
    p.locator('#tabs button').filter(has_text='Địa lý').click()
    for i,expected in enumerate(['10,25833333°','5000 m','1 : 50000','2 km','27 °C','10 °C']):
        p.select_option('#bank',index=i+1)
        expect(p.locator('#geoOut')).to_have_text(expected)
    p.fill('#geoValues','-5 1 9')
    expect(p.locator('#geoOut')).to_have_text('14 °C')
    for bad in ['','x^','x^{','x_1_2',r'\bad','a}']:
        p.fill('#src',bad)
        assert p.is_disabled('#png')
    p.fill('#src','p^2 + q^2')
    with p.expect_download() as download: p.click('#save')
    p.fill('#src','x')
    p.set_input_files('#open',download.value.path())
    expect(p.locator('#src')).to_have_value('p^2 + q^2')
    with p.expect_download() as download: p.click('#png')
    assert download.value.path().read_bytes().startswith(b'\x89PNG')
    for host in ['Word','PowerPoint','Excel']:
        p.route('**/office.js',lambda r:r.fulfill(content_type='application/javascript',body='''
        window.Office={onReady:f=>f({host:"HOST"}),AsyncResultStatus:{Succeeded:1},
          CoercionType:{Ooxml:"xml",Image:"png"},context:{requirements:{isSetSupported:()=>true},
          document:{setSelectedDataAsync:(data,opts,cb)=>{window.out=[data,opts.coercionType];cb({status:1})}}}}
        window.Excel={run:f=>f({sync:async()=>{},workbook:{getActiveCell:()=>({load(){},left:10,top:20,
          worksheet:{shapes:{addImage:d=>{window.out=[d,"png"];return {}}}}})}})}
        '''.replace('HOST',host)))
        p.goto(Path('pane.html').resolve().as_uri())
        p.click('#insert',timeout=3000)
        data,mode=p.evaluate("window.out")
        if host=='Word': ET.fromstring(data)
        else: assert data.startswith('iVBOR') and mode=='png'
        p.unroute('**/office.js')
    assert not errors,errors
    print('PASS: 30 samples, 6 invalid inputs, chemistry, JSON, PNG, 3 mock hosts, responsive layouts.')
    browser.close()
