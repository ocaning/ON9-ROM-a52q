#!/usr/bin/env python3
"""A52 vendor'u (sepolicy 30.0) icin Android 17 tarafinda bulunmayan 30.0 SELinux eslemesini stok dosyalardan uretir.
kullanim: esleme30.py <system koku> <product koku> <vendor koku> <cikti klasoru>
Girdi: S23 8.5 mapping/30.0.cil + 31.0.cil, S23 9.0 mapping/31.0.cil, A52 vendor cil'leri (hepsi stok).
Kural: 8.5'in 30.0 gruplari + 9.0'in 31.0'a sonradan ekledigi tipler; vendor'un bildirmedigi gruplar yazilmaz; 9.0'da kalkmis tipler bildirilir;
vendor'un bildirip kimsenin karsilamadigi adlar, 9.0'da ayni adli tip varsa birebir baglanir."""
import re, sys, os
S, P, V, C = sys.argv[1:5]; F8 = 'stock/s23_previous/'
oku = lambda p: open(p, errors='replace').read()
BOL = {'plat': (S + '/system/etc/selinux/', F8 + 'x_system/system/system/etc/selinux/', 'plat_sepolicy.cil'),
       'system_ext': (S + '/system/system_ext/etc/selinux/', F8 + 'x_system_ext/system_ext/etc/selinux/', 'system_ext_sepolicy.cil'),
       'product': (P + '/etc/selinux/', F8 + 'x_product/product/etc/selinux/', 'product_sepolicy.cil')}
tip = lambda s: set(re.findall(r'^\(type (\S+)\)', s, re.M)); ozn = lambda s: set(re.findall(r'^\(typeattribute (\S+)\)', s, re.M))
grup = lambda s, v: {a: b.split() for a, b in re.findall(rf'^\(typeattributeset (\S+)_{v} \(([^()]*)\)\)', s, re.M)}
vend = oku(V + '/etc/selinux/plat_pub_versioned.cil') + oku(V + '/etc/selinux/vendor_sepolicy.cil'); assert oku(V + '/etc/selinux/plat_sepolicy_vers.txt').strip() == '30.0'
VA, VT = ozn(vend), tip(vend); T = {k: tip(oku(d9 + f)) for k, (d9, _, f) in BOL.items()}; hep = set().union(*T.values()); cikti = {}; kapsanan = set()
for k, (d9, d8, _) in BOL.items():
    s = oku(d8 + 'mapping/30.0.cil'); g, a, b = grup(s, '30_0'), grup(oku(d8 + 'mapping/31.0.cil'), '31_0'), grup(oku(d9 + 'mapping/31.0.cil'), '31_0')
    eski = sorted(t for t in tip(s) if t not in hep); sat = []; ek_say = 0
    for ad, ts in g.items():
        if ad + '_30_0' not in VA: continue
        ek = [] if ad == 'proc_fs_verity' else [t for t in b.get(ad, []) if t not in a.get(ad, []) and t not in ts]
        iyi = [t for t in ts + ek if t in hep or t in eski or t in VT]; ek_say += len(ek)
        if iyi: sat.append((ad, iyi)); kapsanan.add(ad)
    cikti[k] = [';; ON9: stok dosyalardan uretilmis 30.0 eslemesi (arac/yama/esleme30.py)'] + [f'(type {t})' for t in eski] + [f'(expandtypeattribute ({n}_30_0) true)' for n, _ in sat] + [f'(typeattributeset {n}_30_0 ({" ".join(t)}))' for n, t in sat]
    print(f'{k}: {len(sat)} grup, 9.0dan eklenen {ek_say}, kalkmis tip {len(eski)}')
for ad in sorted(set(re.findall(r'^\(typeattribute (\S+)_30_0\)', vend, re.M)) - kapsanan):
    for k in BOL:
        if ad in T[k]: cikti[k].append(f'(typeattributeset {ad}_30_0 ({ad}))'); break
os.makedirs(C, exist_ok=True)
for k, l in cikti.items(): open(f'{C}/{k}_30.0.cil', 'w', newline='\n').write('\n'.join(l) + '\n')
for k in ('plat', 'system_ext'): open(f'{C}/{k}_30.0.compat.cil', 'wb').write(open(BOL[k][1] + 'mapping/30.0.compat.cil', 'rb').read())
