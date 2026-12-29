# Base settings

## A52 framework overlay

The screen cutout, brightness and battery values come from the A52 instead of the S23.

Removed:

- `/product/overlay/framework-res__dm1qxxx__auto_generated_rro_product.apk`

Added, origin: stock A52 software (SM-A525F, Android 14)

- `/product/overlay/framework-res__auto_generated_rro_product.apk`

## S23 hotspot overlay

The S23 overlay turns on bridged hotspot. The A52 Wi-Fi HAL 1.4 does not support it, so the hotspot does not start. With this overlay gone, the stock A52 vendor overlay is used.

Removed:

- `/product/overlay/SoftapOverlay`

## Wi-Fi Aware marked as unavailable

The A52 vendor reports Wi-Fi Aware, but the driver does not support it. After a hotspot attempt the service goes into a loop.

Added, origin: my own file

- `/system/etc/permissions/on9_olmayan_ozellikler.xml`

The file marks `android.hardware.wifi.aware` as an unavailable feature.

## apexd fiemap turned off

On my kernel, the fiemap path of apexd breaks the boot that follows a Play system update.

Set in `/system/build.prop`:

```properties
apexd.config.use_fiemap=false
```

## Default sound names

The ringtone and notification names set by the stock A52 vendor do not exist in the Android 17 software, so an incoming call can stay silent after a clean install. The new names come from the stock S23 sound folder.

Set in `/product/etc/build.prop`:

```properties
ro.config.ringtone=ACH_Galaxy_Bells.ogg
ro.config.notification_sound=ACH_Spaceline.ogg
ro.config.alarm_alert=ACH_Homecoming.ogg
ro.config.ringtone_2=ACH_Atomic_Bell.ogg
ro.config.notification_sound_2=ACH_Signal.ogg
```

## Compatibility tables for the A52 vendor

Android 17 has no compatibility table for a vendor at the Android 11 level. Without these files, a window about an internal problem with the device appears at boot. Table 5 comes from the stock A52 software, and the other two lines are mine.

Added, origin: stock A52 software (SM-A525F, Android 14)

- `/system/etc/vintf/compatibility_matrix.5.xml`

Changed lines in `/system/etc/vintf/compatibility_matrix.device.xml`:

```diff
+        <sepolicy-version>30.0</sepolicy-version>
```

Changed lines in `/system/system_ext/etc/vintf/manifest.xml`:

```diff
-        <version>33</version>
+        <version>30</version>
```
