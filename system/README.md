# System changes

These pages list the changes that ON9 makes to the stock Galaxy S23 system and product files, one section for each change. The patches to Samsung's Java code are in [`patches`](../patches/README.md). The precompiled code made from them is not shown. Changes to the stock A52 vendor files are in [vendor.md](vendor.md).

"Added" also covers files that replace a stock file with the same path. Apart from `ueventd.rc`, the pages don't list the modes and SELinux labels of added files.

| Change | File |
| --- | --- |
| Move system_ext into the system partition | [layout.md](layout.md#move-system_ext-into-the-system-partition) |
| Duplicate property label | [boot.md](boot.md#duplicate-property-label) |
| VNDK 30 package | [boot.md](boot.md#vndk-30-package) |
| Suspend service with the old interface | [boot.md](boot.md#suspend-service-with-the-old-interface) |
| SELinux mapping for the A52 vendor policy | [boot.md](boot.md#selinux-mapping-for-the-a52-vendor-policy) |
| Boot image command line and fstab | [boot.md](boot.md#boot-image-kernel-command-line-and-fstab) |
| A52 framework overlay | [base.md](base.md#a52-framework-overlay) |
| S23 hotspot overlay | [base.md](base.md#s23-hotspot-overlay) |
| Wi-Fi Aware marked as unavailable | [base.md](base.md#wi-fi-aware-marked-as-unavailable) |
| apexd fiemap turned off | [base.md](base.md#apexd-fiemap-turned-off) |
| Default sound names | [base.md](base.md#default-sound-names) |
| Compatibility tables for the A52 vendor | [base.md](base.md#compatibility-tables-for-the-a52-vendor) |
| S23 services that write to efs | [first_boot.md](first_boot.md#s23-services-that-write-to-efs) |
| Samsung location database | [first_boot.md](first_boot.md#samsung-location-database) |
| Fingerprint reader type | [hardware.md](hardware.md#fingerprint-reader-type) |
| Display panel values | [hardware.md](hardware.md#display-panel-values) |
| Battery, thermal, audio and radio values | [hardware.md](hardware.md#battery-thermal-audio-and-radio-values) |
| Model details in Settings | [hardware.md](hardware.md#model-details-in-settings) |
| Home screen animation class | [hardware.md](hardware.md#home-screen-animation-class) |
| Model and product name properties | [hardware.md](hardware.md#model-and-product-name-properties) |
| Bluetooth LE Audio turned off | [hardware.md](hardware.md#bluetooth-le-audio-turned-off) |
| Feature files for charging, covers and car keys | [hardware.md](hardware.md#feature-files-for-charging-covers-and-car-keys) |
| Camera app | [camera.md](camera.md#camera-app) |
| Camera data | [camera.md](camera.md#camera-data) |
| Camera libraries | [camera.md](camera.md#camera-libraries) |
| Camera and FM feature keys | [camera.md](camera.md#camera-and-fm-feature-keys) |
| Video recording crash in the 32 bit mediaserver | [video.md](video.md#video-recording-crash-in-the-32-bit-mediaserver) |
| Green picture in protected video | [video.md](video.md#green-picture-in-protected-video) |
| Video surface change | [video.md](video.md#video-surface-change) |
| Video download crash in the 64 bit libstagefright | [video.md](video.md#video-download-crash-in-the-64-bit-libstagefright) |
| Fingerprint light layer | [fingerprint_display.md](fingerprint_display.md#fingerprint-light-layer) |
| Qualcomm display extension turned off | [fingerprint_display.md](fingerprint_display.md#qualcomm-display-extension-turned-off) |
| Audio effects tuned for the A52 | [audio.md](audio.md#audio-effects-tuned-for-the-a52) |
| NFC | [nfc_fm.md](nfc_fm.md#nfc) |
| FM radio | [nfc_fm.md](nfc_fm.md#fm-radio) |
| Smart View and wireless DeX | [smart_view.md](smart_view.md#smart-view-and-wireless-dex) |
| wificond crash at shutdown | [network.md](network.md#wificond-crash-at-shutdown) |
| Location assistance server | [network.md](network.md#location-assistance-server) |
| Schedtune groups | [system_services.md](system_services.md#schedtune-groups) |
| Label for /dev/ion | [system_services.md](system_services.md#label-for-devion) |
| Entry of a Qualcomm service that never starts | [system_services.md](system_services.md#entry-of-a-qualcomm-service-that-never-starts) |
| S23 location service | [system_services.md](system_services.md#s23-location-service) |
| Samsung device key library | [system_services.md](system_services.md#samsung-device-key-library) |
| Audio eraser in Gallery | [audio_eraser.md](audio_eraser.md#audio-eraser-in-gallery) |
| Sensor listener registration | [sensors_font.md](sensors_font.md#sensor-listener-registration) |
| Choco cooky font | [sensors_font.md](sensors_font.md#choco-cooky-font) |
| ON9 Settings app | [on9_settings.md](on9_settings.md#on9-settings-app) |
| Hide root traces and its boot files | [on9_settings.md](on9_settings.md#hide-root-traces) |
| Thermal policy files | [thermal_fun_mode.md](thermal_fun_mode.md#thermal-policy-files) |
| Snap plugin for Fun mode | [thermal_fun_mode.md](thermal_fun_mode.md#snap-plugin-for-fun-mode) |
| ICCC request numbers | [iccc.md](iccc.md#iccc-request-numbers) |
| Now Brief | [now_brief.md](now_brief.md#now-brief) |
| ON9 Update app | [updater.md](updater.md#on9-update-app) |
| OTA certificate | [updater.md](updater.md#ota-certificate) |
| ON9 version | [identity.md](identity.md#on9-version) |
| Boot log | [identity.md](identity.md#boot-log) |
| Setup wizard after an update | [identity.md](identity.md#setup-wizard-after-an-update) |
| Moving from my earlier release without a wipe | [identity.md](identity.md#moving-from-my-earlier-release-without-a-wipe) |
| Samsung software updater | [removed_apps.md](removed_apps.md#samsung-software-updater) |
| eSIM apps | [removed_apps.md](removed_apps.md#esim-apps) |
| Digital key and car key apps | [removed_apps.md](removed_apps.md#digital-key-and-car-key-apps) |
| S23 Qualcomm apps | [removed_apps.md](removed_apps.md#s23-qualcomm-apps) |
| Snapdragon 8 Gen 2 driver and voice models | [removed_apps.md](removed_apps.md#snapdragon-8-gen-2-driver-and-voice-models) |
| Screen understanding service | [removed_apps.md](removed_apps.md#screen-understanding-service) |
| Bixby voice wake-up | [removed_apps.md](removed_apps.md#bixby-voice-wake-up) |
| Facebook installer | [removed_apps.md](removed_apps.md#facebook-installer) |
| Front camera ring | [display_look.md](display_look.md#front-camera-ring) |
| Full screen Always On Display | [display_look.md](display_look.md#full-screen-always-on-display) |
| Brightness limit for the adaptive refresh rate | [display_look.md](display_look.md#brightness-limit-for-the-adaptive-refresh-rate) |
| SurfaceFlinger settings for the adaptive refresh rate | [display_look.md](display_look.md#surfaceflinger-settings-for-the-adaptive-refresh-rate) |
| Live blur | [display_look.md](display_look.md#live-blur) |
