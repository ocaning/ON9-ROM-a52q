# Removed apps

## Samsung software updater

The Samsung software updater can offer A52 or S23 software and try to write it over the ROM. ON9 Update takes its place.

Removed:

- `/system/priv-app/FotaAgent`

## eSIM apps

The A52 4G has no eSIM chip. The apps look for hardware that is not there and show an empty option in the menu.

Removed:

- `/system/priv-app/EuiccGoogle`
- `/system/priv-app/EuiccService`
- `/system/priv-app/EsimClient`
- `/system/priv-app/EsimKeyString`
- `/product/app/GoogleLpaOverlay`

## Digital key and car key apps

The digital key and the car key need UWB and a security chip, and the A52 has neither.

Removed:

- `/system/priv-app/DigitalKey`
- `/system/priv-app/SamsungCarKeyFw`
- `/system/etc/sysconfig/digitalkey.xml`

## S23 Qualcomm apps

Three S23 Qualcomm apps that run all the time wait for services that the A52 vendor does not have. A persistent app that keeps crashing can drop the phone into recovery mode.

Removed:

- `/system/system_ext/app/QCC`
- `/system/system_ext/priv-app/com.qualcomm.location`
- `/system/system_ext/priv-app/com.qualcomm.qti.services.systemhelper`

## Snapdragon 8 Gen 2 driver and voice models

The graphics driver and the voice wake-up models of the Snapdragon 8 Gen 2 do not run on this processor. The stock A52 packages are used for "Hey Google" enrolment.

Removed:

- `/system/priv-app/GameDriver-SM8550`
- `/product/priv-app/HotwordEnrollmentOKGoogleEx4HEXAGON`
- `/product/priv-app/HotwordEnrollmentXGoogleEx4HEXAGON`

Added, origin: stock A52 software (SM-A525F, Android 14)

- `/product/priv-app/HotwordEnrollmentOKGoogleEx3HEXAGON` (folder)
- `/product/priv-app/HotwordEnrollmentXGoogleEx3HEXAGON` (folder)

## Screen understanding service

The Qaior service, which reads what is on the screen, is for the AI processor of the S23 and does not work on the A52.

Removed:

- `/system/system_ext/priv-app/QaiorScreenUnderstandingService`
- `/system/system_ext/priv-app/screenunderstanding`

## Bixby voice wake-up

The "Hi Bixby" voice wake-up listens to the microphone all the time and needs the audio processor of the S23. Bixby itself stays.

Removed:

- `/system/app/BixbyWakeup`

## Facebook installer

This is the hidden Facebook installer and its shortcut. It can install apps without the user asking for them.

Removed:

- `/system/app/FBAppManager_NS`
- `/system/preload/Facebook_stub_preload`
