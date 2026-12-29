# Network and location

## wificond crash at shutdown

Without this change wificond crashes itself when the Wi-Fi driver is removed first while the phone shuts down. This does not affect normal use.

Changed bytes:

| File | Offset | Old | New |
| --- | --- | --- | --- |
| `/system/system_ext/bin/wificond` | `0x4dda8` | `3f110071` | `3ffd3f71` |
| `/system/system_ext/bin/wificond` | `0x4f468` | `1f110071` | `1ffd3f71` |

## Location assistance server

Neither the A52 vendor `gps.conf` nor the Android 17 files name a location assistance server, so the first position fix takes longer. The server is the public one suggested in the comments of the same file.

Changed lines in `/system/etc/gps_debug.conf`:

```diff
+# ON9: A-GPS sunucusu
+SUPL_HOST=supl.google.com
+SUPL_PORT=7275
```
