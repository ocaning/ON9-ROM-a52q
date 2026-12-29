#!/usr/bin/env python3
"""Samsung kod cozucu hizmetinin (samsung.software.media.c2@1.0) izinli cekirdek cagrisi listesi. Android 17 bionic'i mremap'i yalniz
MREMAP_MAYMOVE (1) ile cagiriyor; stok A52 listesi yalniz 3'u kabul ettigi icin hizmet her acilista olduruluyor, mediaserver kod cozucu
listesini beklerken StorageManagerService kilitleniyor ve ic depolama baglanmiyordu (24 Aralik, ilk acilis). Kural ve eklenen alti cagri
ROM'un kendi com.android.media.swcodec listelerinden (son ucu cokme kaydi icin). Boy ayni kalsin diye yalniz aciklama satirlari kisalir.
kullanim: codec_seccomp.py <stok> <cikti>"""
import sys
b = open(sys.argv[1], 'rb').read(); n = len(b)
def d(a, y):
    global b; assert b.count(a) == 1, a; b = b.replace(a, y)
d(b'\nmremap: arg3 == 3\n', b'\nmremap: arg3 == 3 || arg3 == 1\nfsetxattr: 1\nsendmsg: 1\nsetsockopt: 1\ngetppid: 1\nrecvfrom: 1\nuname: 1\n')
for u in (b'# http://infocenter.arm.com/help/index.jsp?topic=/com.arm.doc.ddi0211h/Babfeega.html\n', b'# for more details.\n'): d(u, b'')
assert n - len(b) >= 2; d(b'mremap: arg3 == 3 || arg3 == 1\n', b'#' * (n - len(b) - 1) + b'\nmremap: arg3 == 3 || arg3 == 1\n'); assert len(b) == n
open(sys.argv[2], 'wb').write(b); print('codec_seccomp: mremap kurali genisletildi, 6 cagri eklendi, boy', n)
