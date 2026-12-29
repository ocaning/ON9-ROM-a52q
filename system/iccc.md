# ICCC service

## ICCC request numbers

Without this change the whole system (system_server) crashes and restarts every 3 to 4 hours. Android 17 inserted the getBldpBlob request into the ICCC service and moved the numbers of the next four requests by one, but the A52 service expects the old numbers. Android 17 asks for getDeviceInfo with 7. On the A52 that is 6, and 7 is initializeMeasurement, so the answer is BAD_VALUE and the unchecked error brings the system down.

The four numbers are set to the A52 ones. The A52 does not have getBldpBlob, so that request goes to the path of the stock code for a missing service.

Changed bytes:

| File | Offset | Old | New |
| --- | --- | --- | --- |
| `/system/lib64/vendor.samsung.hardware.tlc.iccc@1.0.so` | `0xd434` | `c1008052` | `a1008052` |
| `/system/lib64/vendor.samsung.hardware.tlc.iccc@1.0.so` | `0xd6b0` | `e1008052` | `c1008052` |
| `/system/lib64/vendor.samsung.hardware.tlc.iccc@1.0.so` | `0xd9b0` | `01018052` | `e1008052` |
| `/system/lib64/vendor.samsung.hardware.tlc.iccc@1.0.so` | `0xdb70` | `21018052` | `01018052` |
| `/system/lib64/hidl_comm_iccc_client.so` | `0x3670` | `a00200b4` | `15000014` |
