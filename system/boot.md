# Boot

## Duplicate property label

The property `init.svc.vendor.wvkprov_server_hal` is labelled both in the Android 17 system_ext and in the A52 vendor. A duplicate entry stops the property tree from being built, so the line on the system side is commented out. The vendor file stays stock.

Changed lines in `/system/system_ext/etc/selinux/system_ext_property_contexts`:

```diff
-init.svc.vendor.wvkprov_server_hal ...
+# init.svc.vendor.wvkprov_server_hal ...
```

The rest of the line is unchanged and is not shown.

## VNDK 30 package

The A52 vendor asks for VNDK 30 (`ro.vndk.version=30`), and the stock S23 software for Android 17 only has version 33.

Added, origin: stock A52 software (SM-A525F, Android 14)

- `/system/system_ext/apex/com.android.vndk.v30.apex`

## Suspend service with the old interface

The Android 17 suspend service dropped the HIDL interface that the A52 vendor uses. The one from the previous S23 software offers both interfaces, so its binary and manifest are used unchanged. The rc file stays the Android 17 one.

Added, origin: stock S23 software of the previous Android version

- `/system/bin/hw/android.system.suspend-service`
- `/system/etc/vintf/manifest/android.system.suspend-service.xml`

## SELinux mapping for the A52 vendor policy

The A52 vendor policy is version 30.0, and the oldest mapping in Android 17 is 31.0. Without a mapping the SELinux policy does not compile and the phone does not boot.

Added, origin: produced by my script from the stock S23 mappings of this and the previous Android version

- `/system/etc/selinux/mapping/30.0.cil`
- `/system/system_ext/etc/selinux/mapping/30.0.cil`
- `/product/etc/selinux/mapping/30.0.cil`

Added, origin: stock S23 software of the previous Android version, unmodified

- `/system/etc/selinux/mapping/30.0.compat.cil`
- `/system/system_ext/etc/selinux/mapping/30.0.compat.cil`

The script takes the 30.0 groups of the previous version and adds the types that Android 17 later put into its 31.0 mapping. Groups that the vendor does not declare are not written, and types that Android 17 dropped are declared. Names that the vendor declares and no group covers are tied to the type of the same name if Android 17 has one.

## Boot image kernel command line and fstab

For ON9 1.7 and later, the boot image carries four Android boot values:

```
androidboot.flash.locked=1
androidboot.warranty_bit=0
androidboot.vbmeta.device_state=locked
androidboot.verifiedbootstate=green
```

The `avb` flag is removed from the `system`, `product`, `vendor`, `odm`, `prism` and `optics` lines of `fstab.default` in the boot ramdisk, as on the stock A52 software. Without that, init rejects the modified system because of the green verified boot state and the phone stops at the boot logo. The kernel and dtb are the ON9 Kernel 1.6 ones and `dtbo.img` stays the stock file.
