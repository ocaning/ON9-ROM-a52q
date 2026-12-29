# Now Brief

## Now Brief

The Smart Suggestions app of the S23 is the version without AI. The Now Brief screens and the service that feeds the lock screen card are not in it. ON9 uses the full version of the same app from Galaxy Store (7.3.31.4). Its version number is raised to the highest value so that the store does not switch it back to the version without AI. Now Brief also turns itself off if the phone does not report the personal data service. The key for that service is added with the stock S24 value.

Removed:

- `/system/priv-app/SamsungSmartSuggestions/oat/arm64/SamsungSmartSuggestions.odex`
- `/system/priv-app/SamsungSmartSuggestions/oat/arm64/SamsungSmartSuggestions.vdex`

Added, origin: Galaxy Store version 7.3.31.4 with only its version number changed

- `/system/priv-app/SamsungSmartSuggestions/SamsungSmartSuggestions.apk`

Added, origin: the 95 permissions of the stock list plus the ones the app itself declares

- `/system/etc/permissions/privapp-permissions-com.samsung.android.smartsuggestions.xml`

Changed lines in `/system/etc/floating_feature.xml`:

```diff
+<SEC_FLOATING_FEATURE_FRAMEWORK_SUPPORT_PERSONALIZED_DATA_CORE>TRUE</SEC_FLOATING_FEATURE_FRAMEWORK_SUPPORT_PERSONALIZED_DATA_CORE>
```
