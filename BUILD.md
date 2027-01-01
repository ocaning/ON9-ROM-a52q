# Building ON9 yourself

These are the steps I use to put ON9 1.8 together. They are for people who have worked on Android system images before. No script here runs all of them for you.

Everything is provided as is, without any warranty. You do this at your own risk.

## What you need

You get the stock firmware yourself. It is not included or linked here.

| Firmware | Build | Used for |
| --- | --- | --- |
| Galaxy S23, SM-S911B | S911BXXUAGZIF | `system`, `system_ext` and `product`, the base of the ROM |
| Galaxy S23, SM-S911B | S911BXXSAGZK4 | Model files added to `vendor` |
| Galaxy S23, SM-S911B | S911BXXSAFZI1 (Android 16) | Suspend service and the 30.0 SELinux mapping |
| Galaxy A52 4G, SM-A525F | A525FXXSCFYF1 | `vendor`, `odm`, `dtbo.img` and the A52 files named in `system` |
| Galaxy A36, SM-A366B | A366BXXSDDZK4 (Android 17) | Camera app and the Fun mode plug-in |
| Galaxy S24, SM-S921B | S921BXXSJEZK1 and S921BXXSKEZL1 | Audio eraser files |

Two more files come from other places: the Smart Suggestions app from Galaxy Store, and a Samsung font. The pages in `system` name them.

You also need Linux (Ubuntu 22.04 under WSL works) with Python 3, JDK 17, smali and baksmali, e2fsprogs, brotli and `qemu-user-static`. The Android SDK needs platform 37 and build tools 37.0.0, and the NDK I use is r28c. erofs-utils has to be built with Android support, because `mkfs.erofs` needs the `--mount-point`, `--fs-config-file` and `--file-contexts` options. Mine is 1.8.10.

The commands below use `$SDK` for the Android SDK, `$BT` for `$SDK/build-tools/37.0.0` and `$JAR` for `$SDK/platforms/android-37.0/android.jar`.

## 1. Unpack the stock firmware

Unpack the images and keep the mode, owner and SELinux label of every file. You need them again in step 8.

## 2. Prepare the system tree

Move `system_ext` into `system` as described in [`system/layout.md`](system/layout.md), and remove the apps listed in [`system/removed_apps.md`](system/removed_apps.md).

## 3. Patch the Java code

Each folder in [`patches`](patches/README.md) is named after the APK or JAR file it changes. The `patch` tool can't apply these files. Disassemble the dex with baksmali, open the class and method that the patch names, make the change there and assemble the dex again with smali.

Rebuild only the dex files you changed. Keep the order, compression and alignment of the files in the APK or JAR, and put Samsung's original APK Signing Block back. I don't sign the stock apps again.

## 4. Change the system files

Each page in [`system`](system/README.md) names the files to add, where they come from, and the lines or bytes to change.

## 5. Build the parts I wrote

Run these in [`src`](src/README.md).

The `io.on9` classes go into `framework.jar` as its last dex file:

```
mkdir -p out/stubs out/core
javac -source 8 -target 8 -classpath "$JAR" -d out/stubs $(find core/stubs -name '*.java')
javac -source 8 -target 8 -classpath "out/stubs:$JAR" -d out/core $(find core/src -name '*.java')
java -cp "$BT/lib/d8.jar" com.android.tools.r8.D8 --release --min-api 33 --lib "$JAR" \
  --classpath out/stubs --output out $(find out/core -name '*.class')
```

The `TzUtil` class in `core/smali` goes into `framework.jar`; it shadows Samsung's class with the same name. The smali classes in `light` go into `services.jar`, and the ones in `quickpanel` into `SystemUI.apk`. Build `src/cloak/on9_cloak.c` as a freestanding aarch64 binary and install it as `/system/bin/on9_cloak`.

Build each folder in `overlays` with `aapt2`, then align it with `zipalign` and sign it with your own key:

```
aapt2 compile --dir overlays/aod/res -o aod.zip
aapt2 link -I "$JAR" --manifest overlays/aod/AndroidManifest.xml -o aod.apk aod.zip
```

ON9 Settings needs `io.on9.Anahtar` on the class path. The text files of the app are not included, so write your own `res/values/strings.xml` first:

```
mkdir -p out/gen out/key out/settings
aapt2 compile --dir settings/res -o settings.zip
aapt2 link -I "$JAR" --manifest settings/AndroidManifest.xml --java out/gen -o settings.apk settings.zip
javac --release 17 -d out/key core/src/io/on9/Anahtar.java
javac --release 17 -classpath "$JAR:out/key" -d out/settings $(find settings/src out/gen -name '*.java')
java -cp "$BT/lib/d8.jar" com.android.tools.r8.D8 --release --min-api 35 --lib "$JAR" \
  --classpath out/key --output out/settings $(find out/settings -name '*.class')
```

Add `classes.dex` to `settings.apk`, align it and sign it with your own key.

The source of the ON9 Update app is not published, so leave that app and its page out.

The installer needs the C source of [brotli](https://github.com/google/brotli) (`common`, `dec` and `include`) in `installer/brotli` and `lz4.c`, `lz4.h`, `lz4hc.c` and `lz4hc.h` from [LZ4 1.9.3](https://github.com/lz4/lz4/tree/v1.9.3/lib) in `installer/lz4`. Run this in `installer` with the clang of the NDK:

```
clang --target=aarch64-linux-android30 -march=armv8-a -std=gnu11 -O2 -s -static -pthread \
  -Ibrotli/include -o update-binary update-binary.c \
  brotli/common/*.c brotli/dec/*.c lz4/lz4.c lz4/lz4hc.c
```

## 6. Compile the Java code again

The patched framework no longer matches the compiled code that Samsung ships. I run the S23's own `dex2oat64` and `profman` on the computer, with `qemu-aarch64-static` in a chroot of the finished tree. The payload images of the APEX files are mounted under `/apex` in it.

First convert the profiles. `boot-image.prof` belongs to the stock JAR files, so dump it to text with `profman --dump-classes-and-methods` and the stock files, then make a new one with `profman --create-profile-from` and the patched files. Do the same for the profiles of `services.jar` and `semwifi-service.jar`.

Then build the boot image, once for `arm64` (variant `generic`) and once for `arm` (variant `cortex-a9`). `$BCP` is the list of 21 JAR files that the stock `boot.oat` stores under `bootclasspath`. Give `--dex-file` and `--dex-location` for each of them:

```
dex2oat64 --runtime-arg -Xgc:CMC --android-root=/system \
  --runtime-arg -Xbootclasspath:$BCP --runtime-arg -Xbootclasspath-locations:$BCP \
  --dex-file=... --dex-location=... \
  --instruction-set=arm64 --instruction-set-variant=generic --compiler-filter=speed-profile \
  --profile-file=/apex/com.android.art/etc/boot-image.prof --profile-file=new-boot-image.prof \
  --dirty-image-objects=/system/etc/dirty-image-objects \
  --preloaded-classes=/system/etc/preloaded-classes \
  --no-inline-from=core-oj.jar --abort-on-hard-verifier-error \
  --image-format=lz4hc --base=0x70000000 \
  --oat-file=out/arm64/boot.oat --oat-location=/system/framework/arm64/boot.oat \
  --image=out/arm64/boot.art
```

The 39 JAR files of the APEX modules on the boot class path go into an extension of that image, `boot-framework-adservices`. It is built the same way, with `--boot-image=/system/framework/boot.art`, `--single-image` and the profiles in the modules.

Last come the files that Samsung ships compiled with any filter except `verify`, plus `SystemUI.apk`, `TouchWizHome_2017.apk` and `SecSettings.apk`. That makes 53 in ON9 1.8. `$ALL` is the whole boot class path. The class loader context and the filter of a stock file are in its old odex, under `classpath` and `compiler-filter`. I use `speed` for the three apps, `services.jar` and `semwifi-service.jar`:

```
dex2oat64 --runtime-arg -Xgc:CMC --android-root=/system \
  --runtime-arg -Xbootclasspath:$ALL --runtime-arg -Xbootclasspath-locations:$ALL \
  --boot-image=/system/framework/boot.art:/system/framework/boot-framework-adservices.art \
  --class-loader-context="$CLC" --dex-file=$FILE --dex-location=$FILE \
  --oat-file=out/$NAME.odex --oat-location=$DIR/oat/arm64/$NAME.odex \
  --compiler-filter=$FILTER --compilation-reason=prebuilt --copy-dex-files=false \
  --instruction-set=arm64 --instruction-set-variant=generic
```

`services.jar` and `semwifi-service.jar` also get their profile and an app image (`--app-image-file`, `--image-format=lz4`).

## 7. Patch the vendor image

[`system/vendor.md`](system/vendor.md) lists the changes to the A52 `vendor` image. It stays ext4. `odm` and `dtbo.img` are the stock files.

## 8. Build the images

`system` and `product` are EROFS images. The two config files hold the modes, owners and labels from step 1, plus lines for the files you added:

```
mkfs.erofs -zlz4hc -T 0 --mount-point=/system --fs-config-file=system_fs_config \
  --file-contexts=system_file_contexts system.img system/
```

All four images must fit in the super partition of the A52: 10385096704 bytes, with a group limit of 10380902400 bytes. In ON9 1.8, `system` is 7094317056 bytes and `product` 1493573632 bytes.

## 9. Build the kernel

Build it from [ON9-Kernel-a52q](https://github.com/ocaning/ON9-Kernel-a52q) and make `boot.img`.

## 10. Pack the zip

The zip holds these files:

| File | Contents |
| --- | --- |
| `META-INF/com/google/android/update-binary` | The installer from step 5 |
| `p0.br`, `p1.br`, ... | Pieces of the super partition, stored without zip compression |
| `tablo.img` | The first 1 MiB of the super partition |
| `boot.img`, `dtbo.img` | The kernel image and the stock A52 `dtbo.img` |
| `paket.txt` | The list that the installer reads |

The images are placed on the super partition in the order `system`, `vendor`, `product`, `odm`. The first one starts at 1 MiB and each of the others at the next full MiB. Cut them into pieces of at most 512 MiB, and don't let a piece run from one image into the next. Compress the pieces of `system` and `product` with `brotli -q 6` (`.br`) and those of `vendor` and `odm` with gzip (`.gz`).

`tablo.img` has the liblp geometry and the partition table (metadata version 10.0) for two slots, each with its backup. The group is called `qti_dynamic_partitions`.

`paket.txt` looks like this. The `_boy` values are sizes in bytes and the `_sha` values are SHA-256 sums. Each `pN` line has the start and length of a piece in MiB and the SHA-256 of its uncompressed data. `parca` is the number of pieces:

```
bicim=2
ad=ON9 1.8
surum_kodu=10800
super_boy=10385096704
boot_boy=100663296
boot_sha=...
dtbo_boy=25165824
dtbo_sha=...
tablo_sha=...
p0=1 512 ...
p1=513 512 ...
parca=21
```

## Installing

The bootloader must be unlocked and verified boot must be disabled in vbmeta. The installer checks vbmeta and writes nothing if verification is still on.

Back up your data first. If you come from another ROM, format the data partition. Then install the zip from recovery. I recommend [ON9 OrangeFox R12.0](https://github.com/ocaning/ON9-OrangeFox-a52q/releases).
