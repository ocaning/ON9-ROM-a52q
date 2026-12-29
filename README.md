# ON9 changes for the Galaxy A52 4G

ON9 is an unofficial Android 17 ROM for the Samsung Galaxy A52 4G (SM-A525F). It is built from Samsung's stock Galaxy S23 software and the stock A52 vendor image. This repository shows what ON9 1.5 changes in them.

The ROM itself is not here, and neither are Samsung's firmware, apps and libraries or any signing key. You can build it on your own computer from the stock firmware by following the steps below.

## Contents

| Folder | What it shows |
|---|---|
| [`patches`](patches/README.md) | 80 patches to Samsung's Java code, one file per change, with the reason for each |
| [`system`](system/README.md) | 68 changes to system files, settings and libraries, and the changes to the A52 vendor files |
| [`src`](src/README.md) | Source code I wrote: ON9 Settings, the classes the patches call, the package installer, resource overlays, init files and patch scripts |

## Build it yourself

You need a Linux system (Ubuntu under WSL works) and some experience with Android system images. No script here does all of it for you. [BUILD.md](BUILD.md) has the firmware builds to download, the commands and the package format.

1. Unpack the stock S23, A52, A36 and S24 firmware.
2. Move `system_ext` into `system`, remove the apps I left out and make the [patches](patches/README.md) in smali.
3. Make the [system changes](system/README.md) and add the parts built from [`src`](src/README.md).
4. Compile the boot class path, the system server and the patched apps again with the S23's own `dex2oat`.
5. Patch the A52 vendor image, then build the `system` and `product` images.
6. Build `boot.img` from the [kernel source](https://github.com/ocaning/ON9-Kernel-a52q).
7. Pack everything with the installer and install the zip from recovery.

You do this at your own risk. There is no warranty.

## Recovery and kernel

I recommend [ON9 OrangeFox R12.0](https://github.com/ocaning/ON9-OrangeFox-a52q/releases) for installing ON9. It installs ON9 updates by itself when the phone asks for one, and you can copy files to the phone right after Format Data. The source is in [ON9-OrangeFox-a52q](https://github.com/ocaning/ON9-OrangeFox-a52q).

ON9 1.5 comes with ON9 Kernel 1.6: Linux 4.14.190 from Samsung's A52 source, with the changes Android 17 needs and KernelSU-Next for root. The source is in [ON9-Kernel-a52q](https://github.com/ocaning/ON9-Kernel-a52q) under GPL-2.0.

## How to read a patch

Samsung doesn't publish this Java code, so the patches are written in smali, the text form of Android bytecode. A patch shows only the changed lines and up to two lines around them. Those surrounding lines and the removed lines are Samsung's code.

Library changes are listed as byte changes with their offset, old value and new value.

## Where the added files come from

Some hardware and features need files that the S23 software doesn't have. They come from Samsung's stock software for the A52, A36 and S24, or from Galaxy Store. Each page in `system` names the origin of the files it adds. The files themselves are not here.

## Licence

This project is licensed under the [GNU General Public License v3.0](LICENSE). Two files have parts under other licences:

- `src/config/yerli/on9_cgroup.rc`: lines from Android's `init.rc`, [Apache License 2.0](LICENSES/Apache-2.0.txt)
- `src/installer/update-binary.c`: the gzip decoder follows Mark Adler's `puff.c`, [zlib licence](LICENSES/Zlib.txt)

Claude AI was used to write parts of the code and this README.
