#!/system/bin/sh
# ON9: silmeden kurulunca BIR KEZ calisir. Surumu dusen uc uygulamanin eski verisini temizler (yeni surumun verisini eski surum okuyamaz).
# Temiz kurulumda ilk acilista telefon daha kurulmamistir (device_provisioned 0): hicbir sey silinmez, yalniz isaret konur.
# 1.1 ve oncesinde ekran hizi 90'da sabitti ve ayar 2 (yuksek) duruyordu; artik uyarlanir: BIR KEZ 1 (adaptif) yapilir. 60 Hz secimine (0) dokunulmaz.
# Guc tasarrufu acikken ayar gecici 0'dir (eski 2 sonra geri yazilir) ve okunamayan ayar bos doner: ikisinde de isaret konmaz, sonraki acilista yeniden bakilir.
if [ "$(settings get global on9_hz 2>/dev/null)" = null ] && [ "$(settings get global low_power 2>/dev/null)" != 1 ]; then
    h=$(settings get secure refresh_rate_mode 2>/dev/null)
    [ "$h" = 2 ] && settings put secure refresh_rate_mode 1
    [ -n "$h" ] && settings put global on9_hz 1
fi
# ON9 Guncelleme yeni surumu bildirimle haber verir: izin BIR KEZ verilir. Kullanici kapattiysa (USER_SET, USER_FIXED) dokunulmaz; verilemezse isaret konmaz, sonraki acilista yeniden denenir.
if [ "$(settings get global on9_bildirim 2>/dev/null)" = null ]; then
    u=com.on9.guncelleme; b=android.permission.POST_NOTIFICATIONS
    case "$(dumpsys package $u 2>/dev/null | grep "$b: granted=")" in
        *granted=true*|*USER_SET*|*USER_FIXED*) v=0 ;;
        *) pm grant --user 0 $u $b 2>/dev/null; v=$? ;;
    esac
    [ $v = 0 ] && settings put global on9_bildirim 1
fi
[ "$(settings get global on9_gecis 2>/dev/null)" = null ] || exit 0
s=$(getprop ro.on9.surum_kodu); [ -n "$s" ] || exit 0
if [ "$(settings get global device_provisioned 2>/dev/null)" = 1 ]; then
    i=0                                                       # veri ilk kilit acilisindan sonra okunur; acilmazsa sonraki acilista yeniden denenir
    while [ "$(getprop sys.user.0.ce_available)" != true ]; do i=$((i + 1)); [ $i -gt 720 ] && exit 0; sleep 5; done
    for p in com.android.hotwordenrollment.okgoogle com.android.hotwordenrollment.xgoogle com.sec.android.app.fm; do
        log -t ON9 "gecis: $p $(pm clear --user 0 $p 2>&1)"
    done
fi
settings put global on9_gecis "$s"
exit 0
