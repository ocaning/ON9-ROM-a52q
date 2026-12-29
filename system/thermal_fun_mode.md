# Thermal policy and Fun mode

## Thermal policy files

In `SamsungDeviceHealthManagerService.apk` the policy for this model (`assets/siop_model`) is the one from the stock A52 software, without its MW row, which the Android 17 service does not know. `siop_default` and `ssrm_default` keep their stock Android 17 content.

## Snap plugin for Fun mode

When the camera (stock A36, 17.0.00.82) enters Fun mode it looks for the Snap CameraKit plugin. The ROM did not have it, so the camera crashed with `NoClassDefFoundError com.snap.camerakit.lenses.LensesComponent$Lens`. The plugin is now included.

Added, origin: unmodified stock A36 file for Android 17 (version 1.45.3)

- `/system/app/FunModeSDK/FunModeSDK.apk`
  - sha256 `3548963a0e916c1c88645c1f3d7b1dbd7a96989926e65e771602ca6bbb57b059`
