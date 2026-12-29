# ON9 Settings

## ON9 Settings app

This app turns the ON9 options on and off. It has its own row on the main page of the stock Settings app, and SecSettings is not changed for it. Boot stops if the permission list is incomplete, so the app, its permission list and the allow list line are in the same change.

Added, origin: my own file

- `/system/etc/permissions/privapp-permissions-com.on9.ayarlar.xml`

Added, origin: my own app

- `/system/priv-app/On9Ayarlar/On9Ayarlar.apk`

Changed lines in `/system/etc/sysconfig/allowed-system-preload-apps.xml`:

```diff
+    <allowed-system-preload package="com.on9.ayarlar"/>
```
