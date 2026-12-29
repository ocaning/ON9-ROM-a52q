# Fingerprint light and display extension

## Fingerprint light layer

The A52 display driver recognises the fingerprint light by a layer flag (buffer usage bit 34). The S23 has a different kind of sensor, so the Android 17 libraries neither set this bit nor accept it. The bit is given back to the window named `[FP Maskview]`.

Changed bytes:

| File | Offset | Old | New |
| --- | --- | --- | --- |
| `/system/lib64/libui.so` | `0x43670` | `e8ffdff2` | `68ffdff2` |
| `/system/lib64/libui.so` | `0x43674` | `89ffdff2` | `09ffdff2` |
| `/system/lib64/libgui.so` | `0xd5d08` | `0807825266de47f9686a683888000037684246f9480000b5c60100b468c240396a2240f989060091641a41b9651e41b901fdffb021b028911f01007202fdff904224189123018a9a80008052fdc30394` | `68c240396a2240f9890600911f01007220018a9a01fdff902124189163d30394800100b4602646f9012081d28100c0f2080040f9085940f900013fd6050000141f2003d51f2003d51f2003d51f2003d5` |
| `/system/lib64/libgui.so` | `0x75609` | `5b25735d28663a25752c613a2575` | `5b4650204d61736b766965775d00` |

The 80 bytes at `0xd5d08` in `libgui.so` are my own ARM64 code. They take the place of a log message in `BLASTBufferQueue::initialize()`.

## Qualcomm display extension turned off

SurfaceFlinger turns on the Qualcomm display extension when the device launched before Android 14. In Android 17 that extension is built for the new driver and was never tried with the Android 11 driver of the A52. With my own property set to 34, it takes the empty extension path that Samsung uses on newer phones. The general `ro.product.first_api_level` stays at 30, because at 33 or higher system_server calls a device identity service at boot that the A52 does not have.

Set in `/system/build.prop`:

```properties
ro.hw.on9_sf_api_level=34
```

Changed bytes:

| File | Offset | Old | New |
| --- | --- | --- | --- |
| `/system/bin/surfaceflinger` | `0x7ce22` | `726f2e70726f647563742e66697273745f6170695f6c6576656c00` | `726f2e68772e6f6e395f73665f6170695f6c6576656c0000000000` |

The byte change replaces the property name `ro.product.first_api_level` with `ro.hw.on9_sf_api_level`.
