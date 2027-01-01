# Source files

These are source files used in ON9. The comments are in Turkish. The build scripts and tests are not included.

| Folder | What it is |
| --- | --- |
| `settings` | The ON9 Settings app: manifest, Java code and resources. |
| `core/src` | The `io.on9` classes that the patched system classes call. Most of them follow an ON9 switch and return the stock result when it is off. |
| `core/smali` | The `TzUtil` class added to framework.jar. It has the same name as Samsung's class and reports the device as not tampered. |
| `core/stubs` | Empty versions of five hidden Android and Samsung classes, needed only to compile `core/src`. |
| `overlays/aod` | Resource overlay with the brightness curve for the full screen Always On Display. |
| `overlays/camera_ring` | Resource overlay that turns on the ring around the front camera and sets its shape for the A52. |
| `overlays/refresh_rate` | Resource overlay that keeps the screen at 90 Hz when brightness is low. |
| `quickpanel` | Smali classes added to System UI for the quick panel. They skip redraws whose state has not changed and restart an effect when the values it watches change. |
| `light` | Smali class added to the system service for brightness in sunlight. |
| `installer` | The program that recovery runs to install the ROM package and the small updates. |
| `config` | Init scripts, permission files and other small configuration files added to the system. |
| `cloak` | Source of the `on9_cloak` binary that switches the kernel's root hiding feature. |
| `scripts` | Scripts that change or generate single files: the camera app, the feature list and the SELinux mapping. `gui_parmak.s` is the assembly for a small change in `libgui.so`. |
| `scripts/vendor` | Scripts that patch files on the vendor partition, and the list of model folders taken from the stock S23 software. |

The installer uses the Google brotli decoder (MIT licence). `fark.h` and `fark_kur.h` are the part that installs small updates; it also uses LZ4 1.9.3 (BSD 2-Clause licence). Neither library is copied here. The installer in a full ON9 package is the same program without the small update part.

A few other files are missing too. The text files of the settings app (`res/values/strings.xml` and `res/values-tr/strings.xml`) hold the text of its screens. The source and configuration files of the ON9 Update app are not published. `slocation-db.conf` is an empty file, and the Now Brief permission file is mostly Samsung's stock list.

Some comments name build and test files that are not here. `kurucu.c` is `installer/update-binary.c` in this copy, and `a52_kurulum.rc` is installed as `on9_kurulum.rc`.

In comments, 9.0 means the Android 17 software, 8.5 the Android 16 one and 6.1 the Android 14 one. Some vendor scripts mention EROFS. They come from an earlier build method; `vendor` is ext4 now. `fark_sina.h` is used only by test builds of the installer and is not here.

In `scripts`, the paths that start with `stock/` are placeholders for unpacked stock firmware.
