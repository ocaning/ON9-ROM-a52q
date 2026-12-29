# ON9 Update

## ON9 Update app

ON9 Update (`com.on9.guncelleme`) checks a signed list once a day, downloads and verifies the package, and has recovery install it. It is a normal priv-app signed with my own key. It has no permanent process. The daily check is a job, and a foreground service runs only while a package is downloaded and prepared. At boot only a BOOT_COMPLETED receiver runs. The [first boot script](identity.md#moving-from-my-earlier-release-without-a-wipe) gives it the notification permission once and leaves it alone if the user has turned notifications off.

Versions are installed in order. The app offers the first version after the installed one that has a package for this phone, and offers the next one after that is installed.

A new version can come as a small package that holds only the differences from the version before it. The [installer](../src/README.md) first checks that the phone has exactly that earlier version and writes nothing if it doesn't. If the power goes out while it is writing, installing the same package again picks up where it stopped.

Added, origin: my own app

- `/system/priv-app/ON9Guncelleme/ON9Guncelleme.apk`

Added, origin: my own file

- `/system/etc/permissions/privapp-permissions-com.on9.guncelleme.xml`
- `/system/etc/sysconfig/on9_guncelleme.xml`

Changed lines in `/system/etc/sysconfig/allowed-system-preload-apps.xml`:

```diff
+    <allowed-system-preload package="com.on9.guncelleme"/>
```

## OTA certificate

`RecoverySystem.verifyPackage` accepts the signature of a downloaded package only against the certificates in this file, and the stock file holds the ones from Samsung. No other place on the Android side reads it (the stock framework and services were searched).

Added, origin: my own certificate, public half only

- `/system/etc/security/otacerts.zip`
