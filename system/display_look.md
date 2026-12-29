# Display and appearance

## Front camera ring

A black ring is drawn around the camera hole while the front camera is on, so that light from the screen does not leak into the camera in the dark. It is off in the S23 interface and on in the stock A52 software.

Added, origin: my own overlay

- `/product/overlay/SystemUI__on9_kamera_halkasi.apk`

Changed lines in `/system/etc/sysconfig/allowed-system-preload-apps.xml`:

```diff
+	<allowed-system-preload package="com.on9.gorunum.kamerahalkasi"/>
+	<allowed-system-preload package="com.on9.gorunum.tamekranaod"/>
+	<allowed-system-preload package="com.on9.gorunum.ekranhizi"/>
```

The allow list lines for all three overlays on this page are added here.

## Full screen Always On Display

This is the Always On Display with the wallpaper. The A52 panel can show a full frame in low power mode, but the S23 software reports this as off. The brightness curve is mine and follows the 2, 10, 30 and 60 nit steps of the panel, and the feature starts turned off.

Added, origin: my own overlay

- `/product/overlay/framework-res__on9_tam_ekran_aod.apk`

Changed lines in `/system/etc/floating_feature.xml`:

```diff
-<SEC_FLOATING_FEATURE_LCD_CONFIG_AOD_FULLSCREEN>0</SEC_FLOATING_FEATURE_LCD_CONFIG_AOD_FULLSCREEN>
+<SEC_FLOATING_FEATURE_LCD_CONFIG_AOD_FULLSCREEN>1</SEC_FLOATING_FEATURE_LCD_CONFIG_AOD_FULLSCREEN>
```

## Brightness limit for the adaptive refresh rate

With the adaptive refresh rate, the rate stays at 90 Hz while brightness is at or below 84 of 255, so that the change between 60 and 90 Hz is not noticeable on a dark screen. The rule is Android's own. The S23 leaves its values empty, so the numbers are given here.

Added, origin: my own overlay

- `/product/overlay/framework-res__on9_ekran_hizi.apk`

## SurfaceFlinger settings for the adaptive refresh rate

SurfaceFlinger makes the choice between 60 and 90 Hz. The A52 vendor file turns content detection off and has no idle or touch time, so the lines are given in the product partition, which is read last. The touch time of 300 ms is the stock S23 value. The idle time is 1000 ms (S23: 250). The A52 graphics unit is slow, and with a short time the rate goes 90-60-90 in the middle of an animation.

Set in `/product/etc/build.prop`:

```properties
ro.surface_flinger.use_content_detection_for_refresh_rate=true
ro.surface_flinger.set_idle_timer_ms=1000
ro.surface_flinger.set_touch_timer_ms=300
```

## Live blur

Live blur starts turned off, as it was in my earlier releases: the quick panel takes the image behind it once and blurs it. It can be turned on in ON9 Settings under Display. While it is on, my `io.on9.Kanca` class gives system apps the answer TRUE.

Changed lines in `/system/etc/floating_feature.xml`:

```diff
-<SEC_FLOATING_FEATURE_GRAPHICS_SUPPORT_3D_SURFACE_TRANSITION_FLAG>TRUE</SEC_FLOATING_FEATURE_GRAPHICS_SUPPORT_3D_SURFACE_TRANSITION_FLAG>
+<SEC_FLOATING_FEATURE_GRAPHICS_SUPPORT_3D_SURFACE_TRANSITION_FLAG>FALSE</SEC_FLOATING_FEATURE_GRAPHICS_SUPPORT_3D_SURFACE_TRANSITION_FLAG>
```
