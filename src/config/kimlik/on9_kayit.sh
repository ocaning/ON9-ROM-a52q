#!/system/bin/sh
# ON9 acilis kaydi: telefon acilmazsa OrangeFox'tan /cache/on9 klasorune bakilir. Son 4 acilis tutulur, kayit telefondan disari cikmaz.
# Kapatma: /cache/on9/kapali dosyasi ya da persist.on9.kayit=0
umask 007
mkdir -p /cache/on9
[ -e /cache/on9/kapali ] && exit 0
rm -rf /cache/on9/acilis4
[ -d /cache/on9/acilis3 ] && mv /cache/on9/acilis3 /cache/on9/acilis4
[ -d /cache/on9/acilis2 ] && mv /cache/on9/acilis2 /cache/on9/acilis3
[ -d /cache/on9/acilis1 ] && mv /cache/on9/acilis1 /cache/on9/acilis2
mkdir -p /cache/on9/acilis1
cd /cache/on9/acilis1 || exit 1
durum() { echo "$(cut -d' ' -f1 /proc/uptime) $*" >> durum.txt; }
anlik() { # $1 = ad
    getprop > "prop_$1.txt" 2>/dev/null
    ps -A -o PID,PPID,USER,S,ETIME,NAME > "surec_$1.txt" 2>/dev/null
    df -k > "yer_$1.txt" 2>/dev/null
}
durum "basladi $(getprop ro.on9.surum) $(getprop ro.boot.bootreason)"
# onceki acilisin cekirdek kaydi (cokme nedeni burada olur)
[ -r /proc/last_kmsg ] && tail -c 2000000 /proc/last_kmsg > onceki_cekirdek.txt 2>/dev/null
[ -d /sys/fs/pstore ] && for f in /sys/fs/pstore/*; do [ -f "$f" ] && tail -c 1000000 "$f" > "pstore_${f##*/}.txt" 2>/dev/null; done
( dmesg -w 2>/dev/null | head -c 8000000 > cekirdek.txt ) &
/system/bin/logcat -b all -v threadtime -f /cache/on9/acilis1/gunluk.txt -r 4096 -n 3 &
LC=$!
( sleep 45; /system/bin/logcat -d -b all -v threadtime 2>/dev/null | head -c 6000000 > ilk45sn.txt ) &
i=0; bitti=; son=180
while [ $i -lt $son ]; do                                   # 180 x 5 sn = en cok 15 dakika
    sleep 5; i=$((i + 1))
    case $i in 2|6|12|24|60|120|179) anlik "$((i * 5))sn"; durum "yasiyor boot_completed=$(getprop sys.boot_completed) bootanim=$(getprop init.svc.bootanim) zygote=$(getprop init.svc.zygote) crypto=$(getprop ro.crypto.state) vold=$(getprop vold.decrypt)";; esac
    if [ -z "$bitti" ] && [ "$(getprop sys.boot_completed)" = 1 ]; then
        bitti=1; durum "ACILDI"; anlik acildi
        [ "$(getprop persist.on9.kayit)" = 0 ] && { touch /cache/on9/kapali; son=$i; }
        [ $((i + 36)) -lt $son ] && son=$((i + 36))         # acildiktan 3 dakika sonra dur
    fi
    fsync gunluk.txt cekirdek.txt durum.txt 2>/dev/null
done
for f in $(ls -t /data/tombstones 2>/dev/null | grep -v '\.pb$' | head -n 6); do head -n 250 "/data/tombstones/$f" > "cokme_$f.txt" 2>/dev/null; done
anlik son; durum "kayit bitti"; kill $LC 2>/dev/null
pkill -P $$ 2>/dev/null
fsync ./*.txt 2>/dev/null
exit 0
