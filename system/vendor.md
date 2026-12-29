# Vendor

ON9 uses the stock A52 vendor image (SM-A525F, build A525FXXSCFYF1). Eight of its files are patched in place, and their size, mode, owner, SELinux label and date stay the same. After that, three files are removed (one of the eight is among them), the A52 `ueventd.rc` is copied to a second place and stock S23 model files are added. The image is enlarged to make room for them, and the verified boot footer at its end is dropped because it no longer matches the changed content.

## Vibration service log level

The Samsung vibration HAL writes its normal operations, such as vibrator on and off, to the log as errors. 97 log calls change from error to info, and two log blocks (vibrator off and vibrator on) are skipped. Calls that report a real error stay errors.

Changed bytes:

| File | Offset | Old | New |
| --- | --- | --- | --- |
| `/vendor/bin/hw/vendor.samsung.hardware.vibrator-service` | `0xe818` | `a0020037` | `1f2003d5` |
| `/vendor/bin/hw/vendor.samsung.hardware.vibrator-service` | `0xe920` | `40010037` | `1f2003d5` |
| `/vendor/bin/hw/vendor.samsung.hardware.vibrator-service` | `97 offsets below` | `83008052` | `43008052` |

```text
0xe5f4 0xe794 0xfb88 0xfbec 0x11fec 0x12084 0x1211c 0x121b4 0x12254 0x122fc
0x123a4 0x12474 0x12f00 0x13060 0x13368 0x134dc 0x13744 0x13890 0x139dc 0x13a48
0x13ae4 0x13c00 0x13d58 0x14264 0x142d0 0x145a0 0x14608 0x1499c 0x14abc 0x14bd8
0x14dc0 0x14e28 0x15180 0x156f0 0x15878 0x15914 0x15a08 0x15ba8 0x16290 0x162f8
0x16360 0x163c8 0x168a8 0x169b8 0x16a28 0x16b8c 0x197e0 0x19848 0x1aa08 0x1ad50
0x1b118 0x1b2fc 0x1b858 0x1b8c4 0x1b9e4 0x1baa8 0x1bbec 0x1be84 0x1c114 0x1c39c
0x1c75c 0x1c8b4 0x1c9c4 0x1ca34 0x1cbe4 0x1cccc 0x1d244 0x1d4ec 0x1d5e0 0x1e024
0x1e2bc 0x1e3e0 0x1e51c 0x1eb1c 0x1eb8c 0x1ee00 0x1f7fc 0x201a8 0x20210 0x20280
0x202f0 0x203e0 0x20460 0x2063c 0x20810 0x209f4 0x20bb0 0x20dc8 0x214dc 0x21d54
0x21dc0 0x21ee0 0x21fa4 0x222f8 0x22450 0x22560 0x225d0
```

## Voice call audio effects

The S23 audio system does not know the `sec_voice_communication` preprocessing block, so the block is commented out. The opening and closing tags are overwritten with comment marks to keep the file size.

Changed lines in `/vendor/etc/audio_effects_sec.xml`:

```diff
-        <stream type="sec_voice_communication">
+        <!--eam type="sec_voice_communication">
-        </stream>
+        </stre-->
```

## Performance hint at 90 Hz

`GESTURE_DETECTED_HRR` is the gesture hint for 90 Hz and comes when the finger is lifted. SurfaceFlinger runs on the small cores in 97% of the frames, so the hint now sets the small cores to their highest frequency, for frames that do not fit in 11.1 ms. It also sets a lower limit of 85% (650 MHz) for the graphics unit, which stayed at 267 to 430 MHz during panel animations.

Changed lines in `/vendor/etc/hyper/config_chipset.json`, without the lines where only spaces change:

```diff
-            "Resource" : "CoreNumLittleMin",
-            "Value" : "100#"
+     "Resource": "CPULittleMinFreq",
+     "Value": "1804800"
+    },
+    {
+     "Resource": "GPUMinFreq",
+     "Value": "85#"
```

## Stock recovery flasher

This service is disabled so that it does not try to write the stock recovery over the custom one. The file is then removed altogether, see removed files below.

Changed lines in `/vendor/etc/init/vendor_flash_recovery.rc`:

```diff
-    class main
+    disabled
```

## Allowed system calls of the Samsung codec service

Android 17 calls `mremap` only with `MREMAP_MAYMOVE` (1), and the stock A52 list accepts only 3. The codec service was killed at every boot. StorageManagerService locked up while mediaserver waited for the codec list, and internal storage was not mounted. The rule and the six added calls come from the software codec lists of the ROM itself. The last three calls are for crash records. Two comment lines are removed to keep the file size.

Changed lines in `/vendor/etc/seccomp_policy/samsung.software.media.c2-base-policy`:

```diff
-# http://infocenter.arm.com/help/index.jsp?topic=/com.arm.doc.ddi0211h/Babfeega.html
-# for more details.
-mremap: arg3 == 3
+#####################
+mremap: arg3 == 3 || arg3 == 1
+fsetxattr: 1
+sendmsg: 1
+setsockopt: 1
+getppid: 1
+recvfrom: 1
+uname: 1
```

## SELinux labels

The OTG folder of the sm5714 charger gets the same label that Samsung uses for other chips, so that the health HAL can read it. The kernel setting `walt_low_latency_task_threshold` gets the label of the other scheduler settings, so that the performance HAL can write it. To keep the file size, the new lines take the place of lines for chips that the A52 does not have (max77705, smb1355, smb1390, smb1396, pmi8998 and an Exynos I2C path). The other lines of those chips in the same part of the file are replaced with spaces.

Changed lines in `/vendor/etc/selinux/vendor_sepolicy.cil`:

```diff
-(genfscon sysfs /devices/soc/800f000.qcom,spmi/spmi-0/spmi0-02/800f000.qcom,spmi:qcom,pmi8998@2:qcom,qpnp-smb2/power_supply/battery/capacity (u object_r sysfs_batteryinfo ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/a8c000.i2c/i2c-2/2-0010/a8c000.i2c:qcom,smb1390@10:qcom,charge_pump/power_supply/charge_pump_master (u object_r vendor_sysfs_battery_supply ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/88c000.i2c/i2c-2/2-0010/88c000.i2c:qcom,smb1390@10:qcom,charge_pump/power_supply/charge_pump_master (u object_r vendor_sysfs_battery_supply ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/88c000.i2c/i2c-2/2-0008/88c000.i2c:qcom,smb1355@8:qcom,smb1355-charger@1000/power_supply/parallel (u object_r vendor_sysfs_battery_supply ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/88c000.i2c/i2c-2/2-000c/88c000.i2c:qcom,smb1355@c:qcom,smb1355-charger@1000/power_supply/parallel (u object_r vendor_sysfs_battery_supply ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/a8c000.i2c/i2c-2/2-000c/a8c000.i2c:qcom,smb1355@c:qcom,smb1355-charger@1000/power_supply/parallel (u object_r vendor_sysfs_battery_supply ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/a8c000.i2c/i2c-2/2-0008/a8c000.i2c:qcom,smb1355@8:qcom,smb1355-charger@1000/power_supply/parallel (u object_r vendor_sysfs_battery_supply ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/a8c000.i2c/i2c-2/2-0034/a8c000.i2c:qcom,smb1396@34:qcom,div2_cp/power_supply/charge_pump_master (u object_r vendor_sysfs_battery_supply ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/88c000.i2c/i2c-2/2-0010/88c000.i2c:qcom,smb1390@10:qcom,charge_pump/power_supply/charge_pump (u object_r vendor_sysfs_battery_supply ((s0) (s0))))
-(genfscon sysfs /devices/soc/800f000.qcom,spmi/spmi-0/spmi0-02/800f000.qcom,spmi:qcom,pmi8998@2:qpnp,fg/power_supply/bms/capacity (u object_r sysfs_batteryinfo ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/a8c000.i2c/i2c-2/2-0035/a8c000.i2c:qcom,smb1396@35:qcom,div2_cp_slave/power_supply/cp_slave (u object_r vendor_sysfs_battery_supply ((s0) (s0))))
-(genfscon sysfs /devices/soc/800f000.qcom,spmi/spmi-0/spmi0-02/800f000.qcom,spmi:qcom,pmi8998@2:qcom,usb-pdphy@1700/usbpd0/typec (u object_r vendor_sysfs_usb_c ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/800f000.qcom,spmi/spmi-0/spmi0-03/800f000.qcom,spmi:qcom,pmi8998@3:qcom,leds@d000/leds (u object_r sysfs_leds ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/980000.i2c/i2c-5/5-0066/max77705-fuelgauge/power_supply/max77705-fuelgauge/wakeup (u object_r sysfs_wakeup ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/980000.i2c/i2c-5/5-0066/max77705-charger/power_supply/max77705-charger/wakeup (u object_r sysfs_wakeup ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/980000.i2c/i2c-5/5-0066/max77705-charger/power_supply/otg/wakeup (u object_r sysfs_wakeup ((s0) (s0))))
-(genfscon sysfs /devices/platform/138c0000.hsi2c/i2c-5/5-0037/misc/qrandom/status/selftest_status (u object_r sysfs_ski_security_readable ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/99c000.i2c/i2c-26/26-0066/max77705-charger/power_supply/otg (u object_r sysfs_ss_writable ((s0) (s0))))
+(genfscon sysfs /devices/platform/soc/890000.i2c/i2c-22/22-0049/sm5714-charger/power_supply/otg (u object_r sysfs_ss_writable ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/99c000.i2c/i2c-27/27-0066/max77705-charger/power_supply/otg (u object_r sysfs_ss_writable ((s0) (s0))))
+(genfscon proc /sys/kernel/walt_low_latency_task_threshold (u object_r proc_sched ((s0) (s0))))
-(genfscon sysfs /devices/platform/soc/980000.i2c/i2c-5/5-0066/max77705-charger/power_supply/otg (u object_r sysfs_ss_writable ((s0) (s0))))
```

## Battery node retry in the health service

When `battery/lrp` cannot be opened, the health HAL now sets its own not supported flag, so that it does not try again in every cycle.

Changed bytes:

| File | Offset | Old | New |
| --- | --- | --- | --- |
| `/vendor/lib64/hw/android.hardware.health@2.0-impl-2.1-samsung.so` | `0x108c8` | `c004f837` | `8003f837` |

## Wait time of the performance service

The performance HAL waits for `vendor.post_boot.parsed` before it sets up. It checks 401 times at 100 ms intervals (about 40 seconds) and after that only every 60 seconds. On the phone the boot script ended at about 87 seconds and the HAL started at about 31 seconds, so it missed the first loop. Until the next check all performance requests were refused, including those of the camera and of app launches. The first loop now checks 1501 times.

Changed bytes:

| File | Offset | Old | New |
| --- | --- | --- | --- |
| `/vendor/lib64/libqti-perfd.so` | `0x2d968` | `ff460671` | `ff761771` |
| `/vendor/lib64/libqti-perfd.so` | `0x2d988` | `ff460671` | `ff761771` |

## Removed files

The custom recovery deletes these three files on first boot. They are removed from the image beforehand, so that the package matches the state on the phone.

- `/vendor/bin/install-recovery.sh`
- `/vendor/etc/init/vendor_flash_recovery.rc`
- `/vendor/recovery-from-boot.p`

## Device permissions file in the place Android 17 reads

On Android 17, ueventd reads only `/vendor/etc/ueventd.rc`, but the A52 file is `/vendor/ueventd.rc`. If that file is not read, the permissions for `/dev/qseecom` are not set, and keymaster, vold and `/data` lock up one after another. The stock S23 vendor also has its file in `/vendor/etc`. The stock `/system/etc/ueventd.rc` is not changed.

Added, origin: an unchanged copy of the stock A52 file `/vendor/ueventd.rc`

- `/vendor/etc/ueventd.rc` (mode 0644, label `vendor_configs_file`)

## Added S23 models

Android 17 apps look for these models and the stock A52 vendor does not have them. They are unmodified files from the stock S23 vendor (SM-S911B, build S911BXXSAGZK4) and do not depend on the chip.

- `/vendor/etc/petdetector`
- `/vendor/etc/midas/moire_detection`
- `/vendor/etc/midas/deflare`
- `/vendor/etc/saiv/image_understanding/db/doc_rectifier`
- `/vendor/etc/singletake/ClarityScorer`
- `/vendor/etc/singletake/SmartCrop`
- `/vendor/etc/singletake/dynamic_viewing`
