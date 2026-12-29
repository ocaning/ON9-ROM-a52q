# vendor/etc/hyper/config_chipset.json (fix 3 uygulanmis hali): 90 Hz (HRR) hareket ipucuna GPU alt siniri ekler.
# GESTURE_DETECTED_HRR: + GPUMinFreq 85# (650 MHz). Telefonda olculen: 70# -> 565 MHz, 50# -> 430 MHz.
# Ipucu parmak birakilinca gelir, framework TIMEOUT 1600 ms. Panel animasyonunda GPU 267-430 MHz'de kaliyordu.
# Boyut ayni kalsin diye yalnizca bu ipucu blogunun girintisi kisaltilir (her anahtar yine kendi satirinda);
# JSON anlami disinda hicbir sey degismez, diger ipuclari bayt bayt ayni kalir.
# kullanim: python3 hyper_gpu.py <fix3 hali> <cikti>
import sys, json, hashlib
src, dst = sys.argv[1:3]
t = open(src, 'rb').read()
assert hashlib.sha256(t).hexdigest() == '27b0105582b596a4344d0b3b7a593b8752f2739e2ddf8646ae214638051a411a', 'fix 3 hali bekleniyordu'
i0 = t.index(b'"Hint": "GESTURE_DETECTED_HRR"')
i1 = t.index(b'"Hint":', i0 + 10)
blk = t[i0:i1]
bas = (b'"Hint": "GESTURE_DETECTED_HRR",\n'
       b'      "ID": "23",\n'
       b'      "Duration": "500",\n'
       b'      "ResoureList": [\n')
son = b'      ]\n    },\n    {\n      '
assert blk.startswith(bas) and blk.endswith(son), 'blok beklenen bicimde degil'
R = [('CPUMinFreq', '1267200'), ('LPMBias', '5'), ('CPULittleMinFreq', '1804800'), ('GPUMinFreq', '85#')]
B, K = 4, 5
ent = []
for i, (r, v) in enumerate(R):
    ent.append(b' ' * B + b'{\n' +
               b' ' * K + b'"Resource": "' + r.encode() + b'",\n' +
               b' ' * K + b'"Value": "' + v.encode() + b'"\n' +
               b' ' * B + (b'},\n' if i < len(R) - 1 else b'}\n'))
yeni = bas + b''.join(ent) + son
assert len(yeni) <= len(blk), (len(yeni), len(blk))
yeni = yeni + b' ' * (len(blk) - len(yeni))   # sonraki "Hint" satirinin girintisi uzar
assert len(yeni) == len(blk)
n = t[:i0] + yeni + t[i1:]
assert len(n) == len(t)
j0, j1 = json.loads(t), json.loads(n)
h = [x for x in j1['Hints'] if x['Hint'] == 'GESTURE_DETECTED_HRR']; assert len(h) == 1
assert [(r['Resource'], r['Value']) for r in h[0]['ResoureList']] == R
assert h[0]['ID'] == '23' and h[0]['Duration'] == '500'
for x0, x1 in zip(j0['Hints'], j1['Hints']):
    if x0['Hint'] != 'GESTURE_DETECTED_HRR':
        assert x0 == x1
assert len(j0['Hints']) == len(j1['Hints']) and j0['Resources'] == j1['Resources'] and j0.get('Sysfs') == j1.get('Sysfs')
assert t[:i0] == n[:i0] and t[i1:] == n[i1:]
open(dst, 'wb').write(n)
print('yazildi', len(n), hashlib.sha256(n).hexdigest(), 'dolgu', len(blk) - len(bas + b''.join(ent) + son))
print(yeni.decode())
