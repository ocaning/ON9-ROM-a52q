# Screen mirroring

## Smart View and wireless DeX

The HDCP chain for Smart View and wireless DeX is 32 bit in the A52 vendor, so the 32 bit A52 process and libraries are used for the same job. The only missing symbol, the audio constructor of the receiver path that uses the phone like a TV, is made weak so that the library loads.

Added, origin: stock A52 software (SM-A525F, Android 14)

- `/system/bin/remotedisplay`
- `/system/bin/insthk`
- `/system/lib/libhdcp2.so`
- `/system/lib/libremotedisplay_wfd.so`
- `/system/lib/libremotedisplayservice.so`
- `/system/lib/libsecuibc.so`
- `/system/lib/libstagefright_hdcp.so`

Changed bytes:

| File | Offset | Old | New |
| --- | --- | --- | --- |
| `/system/lib/libremotedisplay_wfd.so` | `0xa38` | `12` | `22` |
