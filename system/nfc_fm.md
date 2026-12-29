# NFC and FM radio

## NFC

The A52 has a Samsung NFC chip and the S23 has an NXP one. The configuration file comes from the A52, and the two extra libraries that belong only to NXP are removed.

Removed:

- `/system/lib/libnfc_vendor_extn.so`
- `/system/lib/libnfc_prop_extn.so`
- `/system/lib64/libnfc_vendor_extn.so`
- `/system/lib64/libnfc_prop_extn.so`

Added, origin: stock A52 software (SM-A525F, Android 14)

- `/system/etc/libnfc-nci.conf`

## FM radio

The S23 has no FM chip, so the app and the bridge library are missing from its Android 17 software.

Added, origin: stock A52 software (SM-A525F, Android 14)

- `/system/priv-app/HybridRadio/HybridRadio.apk`
- `/system/etc/permissions/privapp-permissions-com.sec.android.app.fm.xml`
- `/system/etc/sysconfig/preinstalled-packages-com.sec.android.app.fm.xml`
- `/system/lib/libfmradio_jni.so`
- `/system/lib64/libfmradio_jni.so`
- `/system/system_ext/lib/fm_helium.so`
- `/system/system_ext/lib/libfm-hci.so`
- `/system/system_ext/lib/vendor.qti.hardware.fm@1.0.so`
- `/system/system_ext/lib64/fm_helium.so`
- `/system/system_ext/lib64/libfm-hci.so`
- `/system/system_ext/lib64/vendor.qti.hardware.fm@1.0.so`
