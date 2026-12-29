# System services

## Schedtune groups

The A52 kernel gives priority to the foreground app through schedtune, and Android 17 does not set these groups up, so the interface stutters. The two definition files and the group setup have to go in together.

Added, origin: stock A52 software (SM-A525F, Android 14)

- `/system/etc/task_profiles/cgroups_30.json`
- `/system/etc/task_profiles/task_profiles_30.json`

Added, origin: my own file, with the group setup lines of the stock A52 init.rc

- `/system/etc/init/on9_cgroup.rc`

## Label for /dev/ion

Android 17 dropped the label for `/dev/ion`, which the A52 uses for graphics and camera memory. This line puts the label back, which stops the SELinux denials that its absence caused.

Changed lines in `/system/etc/selinux/plat_file_contexts`:

```diff
+/dev/ion		u:object_r:ion_device:s0
```

## Entry of a Qualcomm service that never starts

This Qualcomm service is listed but never started, and a process that asks for it waits forever.

Changed lines in `/system/etc/vintf/manifest.xml`:

```diff
-    <hal format="hidl">
-        <name>vendor.qti.hardware.qccsyshal</name>
-        <transport>hwbinder</transport>
-        <fqname>@1.2::IQccsyshal/qccsyshal</fqname>
-    </hal>
```

## S23 location service

The S23 location service looks for a hardware service that the A52 does not have once per second (598 times on the phone).

Removed:

- `/system/system_ext/etc/init/loc_sys_service.rc`

## Samsung device key library

The Samsung device key asks for KeyMint 2 on the S23, and the A52 has keymaster 4.0. The 64 bit bridge is replaced with the A52 version.

Added, origin: stock A52 software (SM-A525F, Android 14)

- `/system/lib64/lib_nativeJni.dk.samsung.so`
- `/system/lib64/libdk_native_keymaster.so`
