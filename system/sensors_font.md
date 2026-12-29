# Sensors and font

## Sensor listener registration

The Android 17 sensor service asks for a binder function that reports when a listening app is frozen, and the 4.14 kernel does not have it (error -38). Stock code then cancels the registration of the listener. The error is ignored and the registration goes on.

Changed bytes:

| File | Offset | Old | New |
| --- | --- | --- | --- |
| `/system/lib64/libsensorservice.so` | `0x75b14` | `78090035` | `1f2003d5` |
| `/system/lib64/libsensorservice.so` | `0x53520` | `53070035` | `1f2003d5` |

## Choco cooky font

Choco cooky is a Samsung font. Android 17 does not let this old package be installed later, but accepts it in the system partition. PackageManager skips the package if it has no line in the allow list, so the package and its line are added together.

Added, origin: unmodified Samsung font package (com.monotype.android.font.chococooky 1.0.04)

- `/system/app/ChocoEUKor/ChocoEUKor.apk`
  - sha256 `4bc209b03500615a27534e7863147069f374f18d663b9ea88c9dfc721ac94491`

Changed lines in `/system/etc/sysconfig/allowed-system-preload-apps.xml`:

```diff
+    <allowed-system-preload package="com.monotype.android.font.chococooky"/>
```
