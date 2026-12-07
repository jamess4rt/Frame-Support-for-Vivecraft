# Native libraries

The Linux ARM64 libraries in `src/main/resources` are prebuilt. Commands run from the repository root.

| File | Source |
|---|---|
| `libframesupport.so` | `src/main/c/framesupport_shim.c` |
| `natives/linux-arm64/liblwjgl_openvr.so` | LWJGL 3.3.3, `modules/lwjgl/openvr/src/generated/c` (BSD 3-Clause) |
| `natives/linux-arm64/libopenvr_api.so` | OpenVR SDK v1.26.7, `bin/linuxarm64` (BSD 3-Clause) |

The LWJGL and OpenVR licenses are in `src/main/resources/META-INF/licenses`.

To rebuild `libframesupport.so` with [Zig](https://ziglang.org) 0.17.0 and a JDK:

    zig cc -target aarch64-linux-gnu.2.17 -std=gnu11 -O2 -fPIC -shared -s -DNDEBUG -DLWJGL_LINUX -DLWJGL_arm64 -D_GNU_SOURCE -Wl,--no-undefined -Wl,-z,noexecstack -Wl,--version-script,src/main/c/exports.map -Isrc/main/c/include -I<jdk>/include -o src/main/resources/libframesupport.so src/main/c/framesupport_shim.c
