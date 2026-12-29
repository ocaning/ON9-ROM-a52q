# Version and setup

## ON9 version

These lines set the version name, code and date, and ON9 Update uses them to recognise a new version. The system_ext build fingerprint also carries the version code. This way Android (`PackagePartitions.FINGERPRINT`) counts every ON9 release as an update, drops the old app cache and runs its upgrade steps. Without it, my earlier release and all ON9 releases would look like the same build. The `ro.build.fingerprint` that apps see does not change.

Changed lines in `/system/etc/selinux/plat_property_contexts`:

```diff
+ro.on9.surum u:object_r:build_prop:s0 exact string
+ro.on9.surum_kodu u:object_r:build_prop:s0 exact string
+ro.on9.tarih u:object_r:build_prop:s0 exact string
```

Set in `/system/build.prop`:

```properties
ro.on9.surum=1.5
ro.on9.surum_kodu=10500
ro.on9.tarih=20261229
ro.build.display.id=ON9_1.5.CP2A.260605.016.S911BXXUAGZIF
```

Set in `/product/etc/build.prop`:

```properties
ro.build.display.id=ON9_1.5.CP2A.260605.016.S911BXXUAGZIF
```

Set in `/system/system_ext/etc/build.prop`:

```properties
ro.system_ext.build.fingerprint=samsung/dm1qxxx/qssi:17/CP2A.260605.016/S911BXXUAGZIF.ON9.10500:user/release-keys
```

## Boot log

If the phone does not boot, the reason can be read from the `/cache/on9` folder in recovery. The last four boots are kept, and nothing is sent off the phone.

Added, origin: my own file

- `/system/etc/on9_kayit.sh`
- `/system/etc/init/on9_kayit.rc`

The script saves the system log, the kernel log, recent crash records, the properties, the process list and the free space, and stops 3 minutes after boot or after 15 minutes at most. The file `/cache/on9/kapali` or the property `persist.on9.kayit=0` turns it off.

## Setup wizard after an update

This keeps the Samsung setup wizard from opening again when the version changes through an OTA. On a clean install the properties are empty and the wizard works as usual.

Added, origin: my own file

- `/system/etc/init/on9_kurulum.rc`

## Moving from my earlier release without a wipe

When ON9 is installed over my earlier release without a wipe, the old data of the apps whose version went down is cleared once. On a clean install nothing is deleted.

Added, origin: my own file

- `/system/etc/on9_gecis.sh`
- `/system/etc/init/on9_gecis.rc`

The script clears the data of `com.android.hotwordenrollment.okgoogle`, `com.android.hotwordenrollment.xgoogle` and `com.sec.android.app.fm`. It also changes the refresh rate setting from high to adaptive once (`refresh_rate_mode` from 2 to 1), because the rate was fixed at 90 Hz in ON9 1.1 and earlier. A 60 Hz choice is not touched.

The same script gives the ON9 Update app its notification permission once, on the first boot. If the user has turned the notifications off, nothing is changed.
