# vendor/bin/hw/vendor.samsung.hardware.vibrator-service (A52 vendor): Samsung titresim HAL'i normal islemleri
# (Vibrator on/off, writeNode OK, do_on, motor tipi okuma...) android::base::LogMessage ile ERROR (4) seviyesinde basiyor.
#  1) 97 bilgi cagrisinda LogSeverity argumani ERROR -> INFO: "mov w3, #4" -> "mov w3, #2"
#  2) "Vibrator off" (0xe818) ve "Vibrator on for timeoutMs" (0xe920) loglari: ShouldLog sonrasi log bloguna atlayan
#     "tbnz w0, #0, <blok>" komutu NOP yapilir; log blogu atlanir, kod blogun bittigi yerle ayni noktadan devam eder
#     (e818 -> e81c; e920 -> e924 = blok sonu e9b4 ile esdeger). Bu iki blok EROFS'ta 4096 baytlik siniri asmamak icin boyle.
# Hata/fail/errno/denied/abnormal/unsupport iceren cagrilar ERROR olarak kalir. Konum listesi, EROFS pcluster'larina
# (1 blok, lz4) sigacak sekilde secildi (erofs_inplace.py ile ayni sikistirma denemesi).
# kullanim: python3 vib_loglevel.py <orijinal ikili> <cikti>
import sys
src, dst = sys.argv[1], sys.argv[2]
d = bytearray(open(src, 'rb').read())
assert len(d) == 158568, len(d)
SEV = [0xe5f4, 0xe794, 0xfb88, 0xfbec, 0x11fec, 0x12084, 0x1211c, 0x121b4, 0x12254, 0x122fc, 0x123a4, 0x12474, 0x12f00, 0x13060, 0x13368, 0x134dc, 0x13744, 0x13890, 0x139dc, 0x13a48, 0x13ae4, 0x13c00, 0x13d58, 0x14264, 0x142d0, 0x145a0, 0x14608, 0x1499c, 0x14abc, 0x14bd8, 0x14dc0, 0x14e28, 0x15180, 0x156f0, 0x15878, 0x15914, 0x15a08, 0x15ba8, 0x16290, 0x162f8, 0x16360, 0x163c8, 0x168a8, 0x169b8, 0x16a28, 0x16b8c, 0x197e0, 0x19848, 0x1aa08, 0x1ad50, 0x1b118, 0x1b2fc, 0x1b858, 0x1b8c4, 0x1b9e4, 0x1baa8, 0x1bbec, 0x1be84, 0x1c114, 0x1c39c, 0x1c75c, 0x1c8b4, 0x1c9c4, 0x1ca34, 0x1cbe4, 0x1cccc, 0x1d244, 0x1d4ec, 0x1d5e0, 0x1e024, 0x1e2bc, 0x1e3e0, 0x1e51c, 0x1eb1c, 0x1eb8c, 0x1ee00, 0x1f7fc, 0x201a8, 0x20210, 0x20280, 0x202f0, 0x203e0, 0x20460, 0x2063c, 0x20810, 0x209f4, 0x20bb0, 0x20dc8, 0x214dc, 0x21d54, 0x21dc0, 0x21ee0, 0x21fa4, 0x222f8, 0x22450, 0x22560, 0x225d0]
NOPS = {0xe818: 'a0020037', 0xe920: '40010037'}
MOV4, MOV2, NOP = bytes.fromhex('83008052'), bytes.fromhex('43008052'), bytes.fromhex('1f2003d5')
PLT = 0x22ef0
def bl_hedef(o):
    w = int.from_bytes(d[o:o + 4], 'little')
    if (w & 0xfc000000) != 0x94000000: return None
    imm = w & 0x3ffffff
    if imm & 0x2000000: imm -= 0x4000000
    return o + imm * 4
for o in SEV:
    assert bytes(d[o:o + 4]) == MOV4, (hex(o), d[o:o + 4].hex())
    assert any(bl_hedef(o + 4 * k) == PLT for k in range(1, 7)), hex(o)
for o, b in NOPS.items():
    assert bytes(d[o:o + 4]) == bytes.fromhex(b), (hex(o), d[o:o + 4].hex())
for o in SEV:
    d[o:o + 4] = MOV2
for o in NOPS:
    d[o:o + 4] = NOP
open(dst, 'wb').write(d)
print('yazildi: %d log cagrisi ERROR -> INFO, %d log blogu atlandi:' % (len(SEV), len(NOPS)), dst)
