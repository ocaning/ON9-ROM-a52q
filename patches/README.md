# Patches

Each file starts with a title, the reason for the change and the target path. After that comes one section for each changed class or method. Lines that start with - are removed and lines that start with + are added. The other lines are context. The numbers after @@ count from the start of the replaced lines, not from the start of the class. A Places line says how many times the same lines occur and are replaced in that class or method. Without it, they occur once.

## Display

| Change | Target | File |
| --- | --- | --- |
| Set the refresh rate table to 60 and 90 Hz | framework.jar | [framework.jar/refresh-rate-table.patch](framework.jar/refresh-rate-table.patch) |
| Set the panel type to switchable 60 and 90 Hz | framework.jar | [framework.jar/panel-refresh-type.patch](framework.jar/panel-refresh-type.patch) |
| Set the panel power and colour constants to the A52 values | services.jar | [services.jar/panel-power-and-colour-values.patch](services.jar/panel-power-and-colour-values.patch) |
| Reach brightness above 255 through the Samsung light extension | services.jar | [services.jar/sunlight-brightness.patch](services.jar/sunlight-brightness.patch) |
| Use 60 and 90 Hz on the lock screen | SystemUI.apk | [SystemUI.apk/lock-screen-refresh-rates.patch](SystemUI.apk/lock-screen-refresh-rates.patch) |
| Show 60 and 90 Hz in the motion smoothness settings | SecSettings.apk | [SecSettings.apk/motion-smoothness-settings.patch](SecSettings.apk/motion-smoothness-settings.patch) |
| Set the default motion smoothness for a 90 Hz panel | SettingsProvider.apk | [SettingsProvider.apk/motion-smoothness-default.patch](SettingsProvider.apk/motion-smoothness-default.patch) |
| Let the screen rate move between 60 and 90 Hz | services.jar | [services.jar/adaptive-refresh-rate.patch](services.jar/adaptive-refresh-rate.patch) |
| Keep the screen rate fixed while a fingerprint is read | services.jar | [services.jar/fingerprint-refresh-rate-floor.patch](services.jar/fingerprint-refresh-rate-floor.patch) |
| Start with the Always On Display wallpaper turned off | SettingsProvider.apk | [SettingsProvider.apk/aod-wallpaper-default-off.patch](SettingsProvider.apk/aod-wallpaper-default-off.patch) |

## Fingerprint

| Change | Target | File |
| --- | --- | --- |
| Mark the fingerprint reader as optical in the system service | services.jar | [services.jar/optical-reader-system-service.patch](services.jar/optical-reader-system-service.patch) |
| Report the optical reader type in the framework | framework.jar | [framework.jar/optical-reader-framework.patch](framework.jar/optical-reader-framework.patch) |
| Use the optical reader in the fingerprint enrolment window | BiometricSetting.apk | [BiometricSetting.apk/optical-reader-enrolment-window.patch](BiometricSetting.apk/optical-reader-enrolment-window.patch) |
| Put the optical fingerprint mask back on the lock screen | SystemUI.apk | [SystemUI.apk/optical-reader-lock-screen-mask.patch](SystemUI.apk/optical-reader-lock-screen-mask.patch) |

## A52 hardware

| Change | Target | File |
| --- | --- | --- |
| Handle the storage unlock token for a device launched with Android 11 | services.jar | [services.jar/storage-unlock-token.patch](services.jar/storage-unlock-token.patch) |
| Translate USB lock states to the numbers the A52 kernel reads | services.jar | [services.jar/usb-lock-node-values.patch](services.jar/usb-lock-node-values.patch) |
| Offer PASS secure storage only when the phone has a security chip | services.jar | [services.jar/pass-storage-needs-security-chip.patch](services.jar/pass-storage-needs-security-chip.patch) |
| Do not declare a secure element in the system service | services.jar | [services.jar/no-secure-element-system-config.patch](services.jar/no-secure-element-system-config.patch) |
| Use the generic Samsung path for a device without a secure element | framework.jar | [framework.jar/no-secure-element-framework.patch](framework.jar/no-secure-element-framework.patch) |
| Stop the SecureElement app from looking for a missing chip | SecureElement.apk | [SecureElement.apk/no-secure-element-app.patch](SecureElement.apk/no-secure-element-app.patch) |
| Turn off sound coupled vibration | framework.jar | [framework.jar/sound-coupled-vibration-off.patch](framework.jar/sound-coupled-vibration-off.patch) |
| Set the microphone layout version for the A52 | framework.jar | [framework.jar/microphone-layout-version.patch](framework.jar/microphone-layout-version.patch) |
| Set the Wi-Fi capabilities of the A52 | semwifi-service.jar | [semwifi-service.jar/wifi-capabilities.patch](semwifi-service.jar/wifi-capabilities.patch) |
| Skip two Wi-Fi commands the driver does not know | semwifi-service.jar | [semwifi-service.jar/wifi-unknown-commands.patch](semwifi-service.jar/wifi-unknown-commands.patch) |
| Do not start the battery health collector without its file | services.jar | [services.jar/battery-health-collector.patch](services.jar/battery-health-collector.patch) |
| Answer satellite support queries directly | telephony-common.jar | [telephony-common.jar/no-satellite-support.patch](telephony-common.jar/no-satellite-support.patch) |
| Hide the vibration strength slider that does nothing | services.jar | [services.jar/vibration-strength-group.patch](services.jar/vibration-strength-group.patch) |
| Accept the A52 NFC antenna position in Settings | SecSettings.apk | [SecSettings.apk/nfc-antenna-position.patch](SecSettings.apk/nfc-antenna-position.patch) |
| Check whether the radio is on during shutdown | TeleService.apk | [TeleService.apk/radio-check-at-shutdown.patch](TeleService.apk/radio-check-at-shutdown.patch) |
| Remove the S23 Wi-Fi power setting for the camera | semwifi-service.jar | [semwifi-service.jar/wifi-power-with-camera.patch](semwifi-service.jar/wifi-power-with-camera.patch) |
| Fix NFC getting stuck in cover mode after boot | services.jar | [services.jar/nfc-stuck-in-cover-mode.patch](services.jar/nfc-stuck-in-cover-mode.patch) |

## Fixes

| Change | Target | File |
| --- | --- | --- |
| Fix a freeze with native services in an app zygote | services.jar | [services.jar/native-service-app-zygote.patch](services.jar/native-service-app-zygote.patch) |
| Use file transfer as the default USB mode | services.jar | [services.jar/default-usb-file-transfer.patch](services.jar/default-usb-file-transfer.patch) |
| Do not write error records before the record service is ready | services.jar | [services.jar/error-record-service-not-ready.patch](services.jar/error-record-service-not-ready.patch) |
| Fix a null object error for broadcasts on a thread without a Looper | framework.jar | [framework.jar/broadcast-without-looper.patch](framework.jar/broadcast-without-looper.patch) |
| Fix a power menu crash when window blur is off | framework.jar | [framework.jar/power-menu-without-blur.patch](framework.jar/power-menu-without-blur.patch) |
| Fix the flashlight tile staying on after a flash notification | SystemUI.apk | [SystemUI.apk/flashlight-tile-stuck.patch](SystemUI.apk/flashlight-tile-stuck.patch) |
| Fix the wallpaper staying on Always On Display after it is turned off | SystemUI.apk | [SystemUI.apk/aod-wallpaper-stays-on.patch](SystemUI.apk/aod-wallpaper-stays-on.patch) |

## Quick panel and animation

| Change | Target | File |
| --- | --- | --- |
| Remove logging on every frame rate request | framework.jar | [framework.jar/frame-rate-request-logging.patch](framework.jar/frame-rate-request-logging.patch) |
| Turn off expanded canvas blur | framework.jar | [framework.jar/expanded-canvas-blur-off.patch](framework.jar/expanded-canvas-blur-off.patch) |
| Shorten the panel closing animation | SystemUI.apk | [SystemUI.apk/panel-closing-time.patch](SystemUI.apk/panel-closing-time.patch) |
| Stop rebuilding every tile while the quick panel opens | SystemUI.apk | [SystemUI.apk/quick-panel-tile-rebuilds.patch](SystemUI.apk/quick-panel-tile-rebuilds.patch) |
| Empty the recomposition logger of the quick panel | SystemUI.apk | [SystemUI.apk/recomposition-logger.patch](SystemUI.apk/recomposition-logger.patch) |
| Skip redrawing quick panel tiles whose state has not changed | SystemUI.apk | [SystemUI.apk/quick-panel-unchanged-tile-state.patch](SystemUI.apk/quick-panel-unchanged-tile-state.patch) |
| Cut repeated header work while the quick panel opens | SystemUI.apk | [SystemUI.apk/quick-panel-header-work.patch](SystemUI.apk/quick-panel-header-work.patch) |
| Give the quick panel a solid background when live blur is on | SystemUI.apk | [SystemUI.apk/panel-solid-background.patch](SystemUI.apk/panel-solid-background.patch) |

## Log noise

| Change | Target | File |
| --- | --- | --- |
| Skip the display mode search when no rate is requested | services.jar | [services.jar/zero-refresh-rate-search.patch](services.jar/zero-refresh-rate-search.patch) |
| Skip the battery health file when it does not exist | services.jar | [services.jar/battery-health-file.patch](services.jar/battery-health-file.patch) |
| Skip the log error for the missing dedicated tasks folder | services.jar | [services.jar/missing-dedicated-tasks-folder.patch](services.jar/missing-dedicated-tasks-folder.patch) |
| Remove empty process folders found by the app freezer | services.jar | [services.jar/empty-process-folders.patch](services.jar/empty-process-folders.patch) |
| Drop a developer warning for calls from system apps | framework.jar | [framework.jar/system-process-call-warning.patch](framework.jar/system-process-call-warning.patch) |
| Drop the warning for moved settings | framework.jar | [framework.jar/moved-setting-warning.patch](framework.jar/moved-setting-warning.patch) |
| Log unprotected system broadcasts as a warning | services.jar | [services.jar/unprotected-broadcast-warning.patch](services.jar/unprotected-broadcast-warning.patch) |
| Drop permission tag errors for two expected cases | services.jar | [services.jar/permission-tag-errors.patch](services.jar/permission-tag-errors.patch) |
| Do not log missing services before the first unlock | services.jar | [services.jar/service-lookup-before-unlock.patch](services.jar/service-lookup-before-unlock.patch) |
| Log expected job, wake lock and usage states as warnings | services.jar | [services.jar/job-wake-lock-and-usage-warnings.patch](services.jar/job-wake-lock-and-usage-warnings.patch) |
| Shorten the Bluetooth power measurement error | services.jar | [services.jar/bluetooth-power-measurement.patch](services.jar/bluetooth-power-measurement.patch) |
| Log missing system services as a warning | framework.jar | [framework.jar/missing-system-service.patch](framework.jar/missing-system-service.patch) |
| Shorten the unknown feature flag error | framework.jar | [framework.jar/unknown-feature-flag.patch](framework.jar/unknown-feature-flag.patch) |
| Empty the quick panel log methods | SystemUI.apk | [SystemUI.apk/quick-panel-log-methods.patch](SystemUI.apk/quick-panel-log-methods.patch) |
| Drop the "No clock is available" error | SystemUI.apk | [SystemUI.apk/lock-screen-clock-error.patch](SystemUI.apk/lock-screen-clock-error.patch) |
| Make TelephonyUI wait for the first unlock | TelephonyUI.apk | [TelephonyUI.apk/telephony-ui-before-unlock.patch](TelephonyUI.apk/telephony-ui-before-unlock.patch) |
| Drop the error for undefined VoLTE settings | imsservice.apk | [imsservice.apk/undefined-volte-settings.patch](imsservice.apk/undefined-volte-settings.patch) |

## ON9 options

| Change | Target | File |
| --- | --- | --- |
| Show the highlighted notifications section | SystemUI.apk | [SystemUI.apk/notification-priority-ui.patch](SystemUI.apk/notification-priority-ui.patch) |
| Show charging power on the lock screen | SystemUI.apk | [SystemUI.apk/charging-power-on-lock-screen.patch](SystemUI.apk/charging-power-on-lock-screen.patch) |
| Restrict who can read the ON9 settings keys | SettingsProvider.apk | [SettingsProvider.apk/settings-key-permission.patch](SettingsProvider.apk/settings-key-permission.patch) |
| Option to hide developer options from user apps | SettingsProvider.apk | [SettingsProvider.apk/hide-developer-options.patch](SettingsProvider.apk/hide-developer-options.patch) |
| Add the ON9 core classes | framework.jar | [framework.jar/on9-core-classes.patch](framework.jar/on9-core-classes.patch) |
| Option to show a chosen phone model to chosen games | framework.jar | [framework.jar/game-model-identity.patch](framework.jar/game-model-identity.patch) |
| Start reading the ON9 keys at boot | services.jar | [services.jar/read-on9-keys-at-boot.patch](services.jar/read-on9-keys-at-boot.patch) |
| Option to ignore FLAG_SECURE | services.jar | [services.jar/ignore-flag-secure.patch](services.jar/ignore-flag-secure.patch) |
| Option to stop reporting screenshots to apps | services.jar | [services.jar/silent-screenshots.patch](services.jar/silent-screenshots.patch) |
| Option to install an older app version | services.jar | [services.jar/allow-app-downgrade.patch](services.jar/allow-app-downgrade.patch) |
| Option to install apps made for old Android versions | services.jar | [services.jar/allow-old-target-sdk.patch](services.jar/allow-old-target-sdk.patch) |
| Option to skip the Samsung ASKS install block | services.jar | [services.jar/skip-asks-block.patch](services.jar/skip-asks-block.patch) |
| Option to hide chosen apps from other apps | services.jar | [services.jar/hide-apps-from-apps.patch](services.jar/hide-apps-from-apps.patch) |
| Option to turn on notification priority | services.jar | [services.jar/notification-priority.patch](services.jar/notification-priority.patch) |
| Pass the chosen model name to the chosen game | services.jar | [services.jar/game-model-identity-system.patch](services.jar/game-model-identity-system.patch) |
| Report Samsung Pass as not tampered from the boot class path | framework.jar | [framework.jar/samsung-pass-tamper-global.patch](framework.jar/samsung-pass-tamper-global.patch) |
| Set Build.VBMETA_PUBLIC_KEY_DIGEST from the phone's vbmeta digest | framework.jar | [framework.jar/vbmeta-public-key-digest.patch](framework.jar/vbmeta-public-key-digest.patch) |
| Hide hidden packages from PackageInstaller session validation | services.jar | [services.jar/hide-hidden-packages-from-installer.patch](services.jar/hide-hidden-packages-from-installer.patch) |

## Samsung apps

| Change | Target | File |
| --- | --- | --- |
| Draw the Game Booster panel animation on the GPU | GameTools_Dream.apk | [GameTools_Dream.apk/game-booster-panel-animation.patch](GameTools_Dream.apk/game-booster-panel-animation.patch) |
| Show moving rain and snow in the weather app | SamsungWeather.apk | [SamsungWeather.apk/weather-animation-class.patch](SamsungWeather.apk/weather-animation-class.patch) |
| Open text editing and Style in the photo editor | PhotoEditor_AIFull.apk | [PhotoEditor_AIFull.apk/photo-editor-ai-threshold.patch](PhotoEditor_AIFull.apk/photo-editor-ai-threshold.patch) |
| Keep Now Brief on the home screen | TouchWizHome_2017.apk | [TouchWizHome_2017.apk/now-brief-on-home-screen.patch](TouchWizHome_2017.apk/now-brief-on-home-screen.patch) |
| Report a newer AI version to the photo editor and Now Brief | framework.jar | [framework.jar/ai-version-for-editor-and-now-brief.patch](framework.jar/ai-version-for-editor-and-now-brief.patch) |
| Fix Game Booster gauges when the GPU list is empty | GameTools_Dream.apk | [GameTools_Dream.apk/game-booster-empty-gpu.patch](GameTools_Dream.apk/game-booster-empty-gpu.patch) |
| Request language packs as the S23 model | SecSettings.apk | [SecSettings.apk/language-pack-model.patch](SecSettings.apk/language-pack-model.patch) |
| Report the AuthFramework tamper check as not tampered | AuthFramework.apk | [AuthFramework.apk/samsung-pass-tamper-check.patch](AuthFramework.apk/samsung-pass-tamper-check.patch) |
| Report the Samsung Pass root check as not rooted | SamsungPass.apk | [SamsungPass.apk/samsung-pass-root-check.patch](SamsungPass.apk/samsung-pass-root-check.patch) |
