# ON9 Settings

## ON9 Settings app

This app turns the ON9 options on and off. It has its own row on the main page of the stock Settings app, and SecSettings is not changed for it. Boot stops if the permission list is incomplete, so the app, its permission list and the allow list line are in the same change.

Added, origin: my own file

- `/system/etc/permissions/privapp-permissions-com.on9.ayarlar.xml`

Added, origin: my own app

- `/system/priv-app/On9Ayarlar/On9Ayarlar.apk`

Changed lines in `/system/etc/sysconfig/allowed-system-preload-apps.xml`:

```diff
+    <allowed-system-preload package="com.on9.ayarlar"/>
```

## Hide root traces

"Hide root traces" under ON9 Settings > Privacy sets the global setting `on9_kok_gizle` (off by default) and takes effect after a reboot.

Added, origin: my own files

- `/system/bin/on9_cloak`
- `/system/etc/on9_cloak.sh`
- `/system/etc/init/on9_cloak.rc`

At `sys.boot_completed`, `on9_cloak.sh` runs `/system/bin/on9_cloak 1` if the setting is on and `0` if it is off. The binary sets the ON9 cloak feature (KernelSU-Next feature 10100) in the ON9 Kernel; while it is on, non-root app processes cannot find the `/data/adb` tree. Root apps and KernelSU-Next Manager still see it. The source is in `src/cloak/on9_cloak.c`.

The same script sets the `Android/data` and `Android/obb` folders of hidden packages to mode 700, and sets `persist.sys.usb.config` and `sys.usb.config` to `mtp` (Duck Detector counts `sec_charging` as a System Properties risk).
