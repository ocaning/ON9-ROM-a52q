# A52 vendor duzeltmeleri: her dosya AYNI UZUNLUKTA yeniden yazilir (EROFS yerinde yama icin).
# kullanim: python3 vendor_fixes.py <orijinal vendor koku (x/vendor)> <cikti dizini>
import os, sys
import xml.etree.ElementTree as ET

src, out = sys.argv[1], sys.argv[2]

def oku(p):
    return open(os.path.join(src, p), 'rb').read()

def yaz(p, data, orig):
    assert len(data) == len(orig), f'{p}: boyut degisti {len(orig)} -> {len(data)}'
    d = os.path.join(out, p); os.makedirs(os.path.dirname(d), exist_ok=True)
    open(d, 'wb').write(data)
    print(f'  {p}: {sum(a != b for a, b in zip(data, orig))} bayt degisti, boyut {len(data)}')

def tek(s, a, b):
    assert s.count(a) == 1, (a, s.count(a))
    assert len(a) == len(b), (len(a), len(b))
    return s.replace(a, b)

# 1) Perf HAL: v3'e kadar walt_low_latency_task_threshold (0x3/0x36) burada Supported="no" yapiliyordu.
#    v3.1: kernel (legion29ll) bu dugumu sagliyor, bu yuzden targetresourceconfigs.xml STOK haliyle kalir;
#    dugumun SELinux etiketi asagida (4) proc_sched yapilir ki perf HAL yazabilsin.

# 2) Ses: S23 ses sisteminin tanimadigi sec_voice_communication on-isleme blogu yorum yapilir.
p = 'etc/audio_effects_sec.xml'; o = oku(p); s = o
a = s.index(b'<stream type="sec_voice_communication">')
b = s.index(b'</stream>', a)
blok = s[a:b + len(b'</stream>')]
yblok = b'<!--' + blok[4:-3] + b'-->'
assert b'--' not in blok[4:-3]
s = s[:a] + yblok + s[b + len(b'</stream>'):]
ET.fromstring(s)
assert b'type="sec_voice_communication"' in s and s.count(b'<stream type="sec_voice_communication">') == 0
yaz(p, s, o)

# 3) Health HAL: battery/lrp acilamazsa lrpNotSupported bayragini kuran yola dallan (her dongude tekrar denemesin).
#    0x108c8: tbnz w0,#31,0x10960 (open() < 0 ise hata logu) -> tbnz w0,#31,0x10938 (bayragi kur, bir daha deneme)
#    TBNZ imm14: (0x10960-0x108c8)/4=0x26 -> (0x10938-0x108c8)/4=0x1c ; c0 04 f8 37 -> 80 03 f8 37
#    (0x10960'a dogrudan 'b' yazmak lz4 blogunu 4100 bayta cikariyordu; bu hali 2 bayt degistirir)
p = 'lib64/hw/android.hardware.health@2.0-impl-2.1-samsung.so'; o = oku(p); s = bytearray(o)
assert bytes(s[0x108c8:0x108cc]) == b'\xc0\x04\xf8\x37', s[0x108c8:0x108cc].hex()
s[0x108c8:0x108cc] = b'\x80\x03\xf8\x37'
yaz(p, bytes(s), o)

# 4) SELinux (vendor_sepolicy.cil): A52'de olmayan max77705 cipine ait iki genfscon satiri yeniden kullanilir.
#    - sm5714 OTG klasoru Samsung'un diger ciplerdeki gibi sysfs_ss_writable etiketlenir (health HAL okuyabilsin)
#    (netd globalAlert deny'i icin kural EKLENMEDI: kota dosyasi olusuyor ve GLOBAL_ALERT calisiyor;
#     ayrica AOSP neverallow kurallarini ciginiyordu)
p = 'etc/selinux/vendor_sepolicy.cil'; o = oku(p); s = o
e1 = b'(genfscon sysfs /devices/platform/soc/99c000.i2c/i2c-26/26-0066/max77705-charger/power_supply/otg (u object_r sysfs_ss_writable ((s0) (s0))))'
e2 = b''
y1 = b'(genfscon sysfs /devices/platform/soc/890000.i2c/i2c-22/22-0049/sm5714-charger/power_supply/otg (u object_r sysfs_ss_writable ((s0) (s0))))'
# v3.1: kernel'in yeni /proc/sys/kernel/walt_low_latency_task_threshold dugumu diger sched_* dugumleri gibi
# proc_sched etiketlenir (perf HAL: allow vendor_hal_perf_default proc_sched_30_0 file rw). Yeri, asagida
# bosaltilan ilk max77705 satirindan alinir.
y2 = b'(genfscon proc /sys/kernel/walt_low_latency_task_threshold (u object_r proc_sched ((s0) (s0))))'
assert b'walt_low_latency_task_threshold' not in s
assert b'sm5714-charger/power_supply/otg ' not in s
s = tek(s, e1, y1.ljust(len(e1), b' '))
# Ayni EROFS blogunda yer acmak icin A52'de bulunmayan max77705 cipinin diger genfscon satirlari bosluga cevrilir
# (var olmayan sysfs yollarini etiketliyorlar, etkileri yok).
for bos in (
    b'(genfscon sysfs /devices/platform/soc/99c000.i2c/i2c-27/27-0066/max77705-charger/power_supply/otg (u object_r sysfs_ss_writable ((s0) (s0))))',
    b'(genfscon sysfs /devices/platform/soc/980000.i2c/i2c-5/5-0066/max77705-charger/power_supply/otg (u object_r sysfs_ss_writable ((s0) (s0))))',
    b'(genfscon sysfs /devices/platform/soc/980000.i2c/i2c-5/5-0066/max77705-charger/power_supply/otg/wakeup (u object_r sysfs_wakeup ((s0) (s0))))',
    b'(genfscon sysfs /devices/platform/soc/980000.i2c/i2c-5/5-0066/max77705-charger/power_supply/max77705-charger/wakeup (u object_r sysfs_wakeup ((s0) (s0))))',
    b'(genfscon sysfs /devices/platform/soc/980000.i2c/i2c-5/5-0066/max77705-fuelgauge/power_supply/max77705-fuelgauge/wakeup (u object_r sysfs_wakeup ((s0) (s0))))',
):
    assert s.find(bos) < 24415, 'satir ilk EROFS blogunda degil'
    if y2 and y2 not in s:
        assert len(y2) <= len(bos)
        s = tek(s, bos, y2.ljust(len(bos), b' '))
    else:
        s = tek(s, bos, b' ' * len(bos))
    e1 += bos  # parantez sayimi icin
# A52'de olmayan diger ciplerin (smb1355/1390/1396, pmi8998, Exynos hsi2c) ilk bloktaki genfscon satirlari
# (telefonda kontrol edildi: bu yollarin hicbiri yok)
satirlar = s.split(b'\n'); off = 0; yeni_satirlar = []
for l in satirlar:
    if (off + len(l) < 24415 and l.startswith(b'(genfscon sysfs ')
            and any(k in l for k in (b'smb1355', b'smb1390', b'smb1396', b'pmi8998', b'138c0000.hsi2c'))):
        e1 += l
        l = b' ' * len(l)
    yeni_satirlar.append(l); off += len(l) + 1
s = b'\n'.join(yeni_satirlar)
assert s.count(b'(') == o.count(b'(') - e1.count(b'(') - e2.count(b'(') + y1.count(b'(') + y2.count(b'(')
assert s.count(b'(') == s.count(b')')
yaz(p, s, o)
print('vendor duzeltmeleri hazir')
