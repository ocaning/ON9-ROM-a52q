#!/usr/bin/env python3
"""floating_feature.xml: kamera ve FM anahtarlarini A52 donanimina cevirir, ses silgisi anahtarini ekler. Baska anahtara dokunmaz.
kullanim: yerli_ff.py <girdi> <cikti> <stok A52 6.1 floating_feature.xml>
Kural: A52 6.1'de olan kamera/FM anahtari A52 degerini alir; A52'de olmayan kamera/FM anahtari cikar. Ayrik kalanlar asagida nedeniyle yazili."""
import re, sys
import xml.etree.ElementTree as ET
gir, cik, a52 = sys.argv[1:4]; O = 'SEC_FLOATING_FEATURE_'
KAL = {  # 9.0'da gelen, donanima bagli olmayan anahtarlar; stok A36 9.0 (ayni kamera uygulamasi) ayni degeri tasir
    'CAMERA_CONFIG_MOTIONPHOTO_CAPTURE_MODE', 'CAMERA_CONFIG_MOTIONPHOTO_DEFAULT_SOUND_TIMING', 'CAMERA_CONFIG_MOTIONPHOTO_DEFAULT_SOUND_TYPE',
    'CAMERA_CONFIG_MOIRE_REMOVAL', 'CAMERA_CONFIG_AI_DEFLICKER', 'CAMERA_CONFIG_WINE_DETECTOR', 'CAMERA_SUPPORT_PREWARMING_LEVEL',
    'CAMERA_CONFIG_VERSION_FILTER_PROVIDER'}   # filtre saglayicisi S23 9.0'in kendi uygulamasi (8); A52'nin 5'i eski uygulamayi anlatir
EK = {'AUDIO_CONFIG_MULTISOURCE_SEPARATOR': '{FastScanning_6, SourceSeparator_4, Version_1.3.0}'}   # stok S24 degeri; kitapliklari 58_ses_silgisi karti koyar
CODEC = 'image_codec.samsung.v2'               # 9.0'in APEX'teki goruntu cozucusu; stok S23 9.0 degerinde var, A52 6.1'de yok
al = lambda p: open(p, encoding='utf-8').read()
D = re.compile(r'<(' + O + r'\w+)>(.*?)</\1>', re.S); t = al(gir); s = dict(D.findall(t)); a = dict(D.findall(al(a52)))
bizim = lambda k: k.startswith((O + 'CAMERA_', O + 'FMRADIO_'))
H = {k: v for k, v in a.items() if bizim(k)}
for k in KAL:
    if O + k in s: H[O + k] = s[O + k]
v = O + 'CAMERA_CONFIG_VENDOR_LIB_INFO'
if CODEC in s.get(v, '') and CODEC not in H[v]: H[v] += ',' + CODEC
H.update({O + k: d for k, d in EK.items()}); degis = eklenen = cikan = 0
for k in [k for k in s if bizim(k) and k not in H]: t, n = re.subn(r'[ \t]*<' + k + r'>.*?</' + k + r'>[ \t]*\r?\n?', '', t, flags=re.S); assert n == 1, (k, n); cikan += 1
for k, d in H.items():
    y = f'<{k}>{d}</{k}>'
    if k not in s: i = t.rindex('</SecFloatingFeatureSet>'); t = t[:i] + f'    {y}\n' + t[i:]; eklenen += 1
    elif s[k] != d: assert t.count(f'<{k}>{s[k]}</{k}>') == 1, k; t = t.replace(f'<{k}>{s[k]}</{k}>', y); degis += 1
n = dict(D.findall(t)); ET.fromstring(t.encode())
assert {k: x for k, x in n.items() if not bizim(k) and k not in H} == {k: x for k, x in s.items() if not bizim(k) and k not in H}, 'baska anahtar degisti'
assert {k: x for k, x in n.items() if bizim(k)} == {k: x for k, x in H.items() if bizim(k)}
open(cik, 'w', encoding='utf-8', newline='\n').write(t); print(f'floating_feature: {degis} degisti, {eklenen} eklendi, {cikan} cikti')
