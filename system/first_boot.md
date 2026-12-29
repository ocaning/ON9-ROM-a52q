# First boot

## S23 services that write to efs

Two S23 services write to `/efs` permanently on first boot: dhkprov writes HDCP key files and heatmap writes a battery record. `/efs` is the identity partition of the phone, and Format Data does not bring it back. The stock A52 software has neither service, so their rc files are removed. The binaries stay stock and nothing starts them.

Removed:

- `/system/etc/init/dhkprov.rc`
- `/system/etc/init/init.sec-heatmap.rc`

## Samsung location database

The Samsung location service runs inside system_server and opens its database encrypted when this file is missing. That path crashed system_server on the phone in one of my earlier logs, which is a boot loop risk. The added file is empty.

Added, origin: my own file

- `/system/etc/slocation-db.conf`
