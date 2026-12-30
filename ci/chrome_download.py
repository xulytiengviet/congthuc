"""Observe Chrome's own download status. Do not open files, dismiss warnings, or change protection settings."""
import datetime, hashlib, json, os, tempfile, time
from pathlib import Path
from selenium import webdriver
from selenium.webdriver.common.by import By

url='https://xulytiengviet.github.io/congthuc/'
name='CongThucSTEM-Setup.exe'
expected=json.loads(Path('release-rc2.json').read_text())['sha256']
report=dict(url=url+name,expected=expected,utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),
            observation='INCONCLUSIVE',mode='Windows Chrome WebDriver, fresh profile',executed=False)
try:
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as folder:
        options=webdriver.ChromeOptions()
        options.binary_location=str(Path(os.environ['ProgramFiles'])/'Google/Chrome/Application/chrome.exe')
        options.add_experimental_option('excludeSwitches',['disable-client-side-phishing-detection','disable-background-networking','disable-component-update'])
        options.add_experimental_option('prefs',{'download.default_directory':folder})
        with webdriver.Chrome(options=options) as driver:
            report['version']=driver.capabilities['browserVersion']
            driver.set_page_load_timeout(40)
            driver.get(url)
            driver.find_element(By.CSS_SELECTOR, 'a[download][href="CongThucSTEM-Setup.exe"]').click()
            driver.switch_to.new_window('tab')
            driver.get('chrome://downloads/')
            path=Path(folder)/name
            for i in range(40):
                time.sleep(1)
                entry=driver.execute_script("""
                    const item=document.querySelector('downloads-manager')?.shadowRoot?.querySelector('downloads-item');
                    if(!item)return null;
                    const d=item.data||{};
                    return {state:d.state??null,dangerType:d.dangerType??null,
                      dangerous:d.isDangerous??null,visible:item.shadowRoot?.innerText?.slice(0,300)||''};
                """)
                if entry:
                    report['download_ui']=entry
                    if entry['dangerous'] or any(x in str(entry['state']).upper() for x in ['DANGEROUS','BLOCKED','INSECURE']):
                        report['observation']='WARNING_OR_BLOCK'
                        break
                if path.is_file() and i>=3:
                    report['sha256']=hashlib.sha256(path.read_bytes()).hexdigest()
                    report['observation']='DOWNLOADED_HASH_MATCH' if report['sha256']==expected else 'HASH_MISMATCH'
                    break
finally:
    Path('chrome-report.json').write_text(json.dumps(report,indent=2),encoding='utf8')
    print(json.dumps(report))
if report['observation']!='DOWNLOADED_HASH_MATCH':
    raise SystemExit('Review Chrome download status')
