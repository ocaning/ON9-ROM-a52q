#!/system/bin/sh
# ON9: "kök izlerini gizle" (Settings.Global on9_kok_gizle) anahtarına göre
# on9_cloak KSU feature'ını açar/kapatır. Varsayılan kapalı. Root (init) çalıştırır.
v=$(settings get global on9_kok_gizle 2>/dev/null)
if [ "$v" = 1 ]; then /system/bin/on9_cloak 1; else /system/bin/on9_cloak 0; fi
# Gizli uygulamalarin Android/data ve Android/obb dizinleri FUSE'ta baska
# uygulamalara 'var' gorunuyordu. Sahibinin erisimini koru, geri kalanina kapat.
list=$(settings get global on9_gizlenen 2>/dev/null)
case "$list" in ''|null) list=;; esac
oldifs=$IFS
IFS=,
for p in $list; do
  case "$p" in ''|*[!A-Za-z0-9._]*) continue;; esac
  for d in /data/media/0/Android/data /data/media/0/Android/obb; do
    [ -d "$d/$p" ] && chmod 700 "$d/$p"
  done
done
IFS=$oldifs
# Duck System Properties: sec_charging yuksek riskli sayiliyor.
setprop persist.sys.usb.config mtp
setprop sys.usb.config mtp 2>/dev/null
