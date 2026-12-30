"""Smoke-test the web deployment. Never open an executable or override browser security."""
import tempfile,datetime,json,os
from pathlib import Path
from selenium import webdriver
from selenium.webdriver.common.by import By
from selenium.webdriver.support.ui import WebDriverWait
url='https://xulytiengviet.github.io/congthuc/'
report=dict(url=url,utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),
            result='INCOMPLETE',scope='Web rendering and editor, not a Google verdict')
try:
    options=webdriver.ChromeOptions()
    options.binary_location=str(Path(os.environ['ProgramFiles'])/'Google/Chrome/Application/chrome.exe')
    options.add_experimental_option('excludeSwitches',['disable-client-side-phishing-detection','disable-background-networking','disable-component-update'])
    folder=tempfile.TemporaryDirectory()
    options.add_experimental_option("prefs",{"download.default_directory":folder.name})
    with folder, webdriver.Chrome(options=options) as driver:
        report['version']=driver.capabilities['browserVersion']
        driver.set_page_load_timeout(35)
        driver.get(url)
        assert driver.current_url==url
        assert 'Công Thức STEM' in driver.title
        links=driver.find_elements(By.CSS_SELECTOR,'a[href*=".exe"],a[href*=".zip"],a[href*="/releases"]')
        assert [link.get_attribute('href') for link in links]==['https://github.com/xulytiengviet/congthuc/releases/download/v1.0.0-rc.3/CongThucSTEM-Setup.exe','https://github.com/xulytiengviet/congthuc/releases/tag/v1.0.0-rc.3']
        assert 'chưa ký số' in driver.find_element(By.ID,'desktop').text
        local=Path(folder.name)/"CongThucSTEM.html"
        driver.find_element(By.CSS_SELECTOR,'a[download="CongThucSTEM.html"]').click()
        WebDriverWait(driver,25).until(lambda d:local.exists() and local.read_bytes()==Path(local.name).read_bytes())
        driver.get(local.as_uri())
        WebDriverWait(driver,10).until(lambda d:len(d.find_elements(By.CSS_SELECTOR,'#tabs button'))==5)
        driver.find_elements(By.CSS_SELECTOR,'#tabs button')[-1].click()
        assert driver.find_element(By.ID,'geoOut').text=='10,25833333°'
        report['offline']='DOWNLOAD_AND_LOCAL_EDITOR_OK'
        driver.get(url)
        driver.find_element(By.CSS_SELECTOR,'a.btn[href="demo.html"]').click()
        WebDriverWait(driver,10).until(lambda d:len(d.find_elements(By.CSS_SELECTOR,'#tabs button'))==5)
        assert driver.current_url==url+'demo.html'
        driver.find_elements(By.CSS_SELECTOR,'#tabs button')[-1].click()
        assert driver.find_element(By.ID,'geoOut').text=='10,25833333°'
        report['result']='WEB_EDITOR_LOADED'
finally:
    Path('web-chrome-check.json').write_text(json.dumps(report,indent=2),encoding='utf8')
    print(json.dumps(report))
