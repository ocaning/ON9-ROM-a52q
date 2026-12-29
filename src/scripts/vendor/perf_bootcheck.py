# vendor/lib64/libqti-perfd.so (A52 perf HAL 2.2): perfmodule_init, Target::InitializeTarget'tan once
# vendor.post_boot.parsed ozelligini bekliyor:
#   1. dongu: 100 ms aralikla 401 deneme (~40 sn)   [0x2d968 ve 0x2d988: "cmp w23, #401"]
#   2. dongu: bulunamazsa 60 SANIYE aralikla deneme
# Port'ta acilis uzun surdugu icin init.qcom.post_boot.sh ~87. sn'de bitiyor; perf HAL ~31. sn'de basladigindan ilk dongu
# kaciriyor, hedef kurulumu 60 sn sonraki kontrole kaliyor. Bu arada tum perf istekleri reddediliyor
# ("Request not accepted, as target initialization is not complete"): acilistaki kamera perflock hatalari
# (chxsecperf AcquirePerfLock failed) ve uygulama acilis hizlandirmalari.
# Duzeltme: ilk dongunun deneme sayisi 401 -> SAYI (100 ms aralik korunur). Iki "cmp w23,#imm" komutu degisir.
# kullanim: python3 perf_bootcheck.py <orijinal> <cikti> [SAYI]
import sys
src, dst = sys.argv[1], sys.argv[2]
SAYI = int(sys.argv[3]) if len(sys.argv) > 3 else 1501
assert 402 <= SAYI <= 4095
d = bytearray(open(src, 'rb').read())
def cmp_w23(imm):
    return (0x7100001F | (imm << 10) | (23 << 5)).to_bytes(4, 'little')
ESKI, YENI = cmp_w23(401), cmp_w23(SAYI)
assert ESKI == bytes.fromhex('ff460671')
# baglam dogrulamasi: property_get + atoi + usleep(100000) dongusu
assert d.find(b'vendor.post_boot.parsed\x00') == 0xedf0
assert d[0x2d974:0x2d97c] == bytes.fromhex('00d490522000a072'), d[0x2d974:0x2d97c].hex()   # mov w0,#34464 / movk w0,#1,lsl#16 = 100000 us
assert d[0x2d9f8:0x2da00] == bytes.fromhex('00e090526072a072'), d[0x2d9f8:0x2da00].hex()   # 2. dongu: 60.000.000 us
for o in (0x2d968, 0x2d988):
    cur = bytes(d[o:o + 4])
    if cur == YENI:
        continue
    assert cur == ESKI, (hex(o), cur.hex())
    d[o:o + 4] = YENI
open(dst, 'wb').write(d)
print(f'yazildi: post_boot ilk kontrol {401} -> {SAYI} deneme (100 ms):', dst)
