# Partition layout

## Move system_ext into the system partition

The A52 super partition holds system, vendor, product and odm, but no system_ext. The contents of system_ext are moved into `/system/system_ext`, and `/system_ext` in the root becomes a link to that folder.

Link added:

- `/system_ext` points to `/system/system_ext`
