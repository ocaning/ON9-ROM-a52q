# vendor/etc/hyper/config_chipset.json: 90 Hz (HRR) hareket ipucunda kucuk cekirdekleri de hizlandir.
# GESTURE_DETECTED_HRR: CoreNumLittleMin 100# -> CPULittleMinFreq 1804800 (kucuk kume en yuksek frekans).
# SurfaceFlinger (RT) karelerin %97'sinde kucuk cekirdekte; 90 Hz'te 11,1 ms'ye sigmayan SF/RenderThread kareleri icin.
# Boyut ayni kalsin diye ayni girdiden 3 bosluk silinir (JSON anlami degismez). 60 Hz GESTURE_DETECTED degismez.
# kullanim: python3 hyper_hrr.py <orijinal> <cikti>
import sys, json, hashlib
src, dst = sys.argv[1:3]
t = open(src, 'rb').read()
assert hashlib.sha256(t).hexdigest() == '28dd64496d33be21e13aae67a1b4d29581d7a0daffa974b06e33d278aee936a8', 'beklenmeyen dosya'
NL = b'\n'
i0 = t.index(b'"Hint": "GESTURE_DETECTED_HRR"')
i1 = t.index(b'"Hint":', i0 + 10)
blk = t[i0:i1]
eski_r = b'"Resource" : "CoreNumLittleMin",' + NL + b'            "Value" : "100#"'
yeni_r = b'"Resource" : "CPULittleMinFreq",' + NL + b'            "Value" : "1804800"'
assert blk.count(eski_r) == 1, 'hedef kaynak bulunamadi'
yeni = blk.replace(eski_r, yeni_r)
for a, b in ((b'"ID" : "23"', b'"ID": "23"'),
             (b'"Resource" : "CPUMinFreq"', b'"Resource": "CPUMinFreq"'),
             (b'"Resource" : "LPMBias"', b'"Resource": "LPMBias"')):
    assert yeni.count(a) == 1, a
    yeni = yeni.replace(a, b)
assert len(yeni) == len(blk), (len(yeni), len(blk))
n = t[:i0] + yeni + t[i1:]
j0, j1 = json.loads(t), json.loads(n)
h = [x for x in j1['Hints'] if x['Hint'] == 'GESTURE_DETECTED_HRR']; assert len(h) == 1
assert [(r['Resource'], r['Value']) for r in h[0]['ResoureList']] == [('CPUMinFreq', '1267200'), ('LPMBias', '5'), ('CPULittleMinFreq', '1804800')]
assert any(r['Name'] == 'CPULittleMinFreq' for r in j1['Resources']), 'CPULittleMinFreq kaynagi chipset Resources icinde yok'
for x0, x1 in zip(j0['Hints'], j1['Hints']):
    if x0['Hint'] != 'GESTURE_DETECTED_HRR':
        assert x0 == x1
assert len(j0['Hints']) == len(j1['Hints']) and j0['Resources'] == j1['Resources'] and j0.get('Sysfs') == j1.get('Sysfs')
open(dst, 'wb').write(n)
print('yazildi', len(n), hashlib.sha256(n).hexdigest())
