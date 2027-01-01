# Video

## Video recording crash in the 32 bit mediaserver

Without this change the 32 bit mediaserver crashes on the first video recording: 512 bytes are read into a 255 byte buffer and the system kills the process. The read length is now taken from the size of the buffer, minus one byte for the closing zero (`mov r2, r4`, then `subs r2, #1`).

Changed bytes:

| File | Offset | Old | New |
| --- | --- | --- | --- |
| `/system/lib/libstagefright.so` | `0xa5590` | `4ff40072` | `2246013a` |

## Green picture in protected video

Protected video showed a green picture because the data range check rejects the buffer of the old vendor decoder. I measured this on the phone.

Changed bytes:

| File | Offset | Old | New |
| --- | --- | --- | --- |
| `/system/lib64/libstagefright_foundation.so` | `0x1c008` | `e80200b4` | `1f2003d5` |
| `/system/lib/libstagefright_foundation.so` | `0x12c7c` | `a3b1` | `00bf` |

## Video surface change

When a video moves to a small window or to full screen, the sequence number of the surface can go backwards. The decoder then stopped (generation number mismatch).

Changed bytes:

| File | Offset | Old | New |
| --- | --- | --- | --- |
| `/system/lib64/libgui.so` | `0xfb618` | `08e540b91f01096be1190054` | `09e500b91f2003d51f2003d5` |

## Video download crash in the 64 bit libstagefright

WhatsApp crashed while downloading a video: the 64 bit codec loop read 512 bytes into a 255 byte stack buffer in `ACodec::reconfigEncoder4OtherApps`, and FORTIFY killed the process. As in the 32 bit fix above, the read length now comes from the size of the buffer minus one: `mov w2, #0x200` at `0xf2344` becomes `mov w4, #0xff`, and at `0xf234c` the old `mov w4, #0xff` becomes `sub w2, w4, #1`. The 32 bit decoder already had its fix.

Changed bytes:

| File | Offset | Old | New |
| --- | --- | --- | --- |
| `/system/lib64/libstagefright.so` | `0xf2344` | `02408052` | `e41f8052` |
| `/system/lib64/libstagefright.so` | `0xf234c` | `e41f8052` | `82040051` |
