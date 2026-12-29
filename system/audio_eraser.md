# Audio eraser

## Audio eraser in Gallery

The audio eraser in Gallery is turned off in the S23 software. Its engine, the libraries it uses and its models exist in the stock S24 software. Samsung's apps look for the engine in a feature key that the S23 file does not have, so the key is added with the stock S24 value.

Added, origin: unmodified stock S24 software (build S921BXXSJEZK1)

- `/system/lib64/libsbs.so`
- `/system/lib64/libmultisourceseparator.so`
- `/system/lib64/libmultisourceseparator.audio.samsung.so`
- `/system/lib64/libtensorflowlite_gpu_delegate.so`
- `/system/lib64/libveframework.videoeditor.samsung.so`
- `/system/etc/fastScanner.tflite`
- `/system/etc/mss_v0.23.0_VMWO_2_fp32.sorione`

Added, origin: unmodified stock S24 software (build S921BXXSKEZL1)

- `/system/etc/public.libraries-audio.samsung.txt`

Changed lines in `/system/etc/floating_feature.xml`:

```diff
+<SEC_FLOATING_FEATURE_AUDIO_CONFIG_MULTISOURCE_SEPARATOR>{FastScanning_6, SourceSeparator_4, Version_1.3.0}</SEC_FLOATING_FEATURE_AUDIO_CONFIG_MULTISOURCE_SEPARATOR>
```
