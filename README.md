# meta-qmltui

Official OpenEmbedded / Yocto Project layer for **[QmlTui](https://github.com/qmltui/qmltui)** — retained-mode QML terminal UIs on `QCoreApplication` (`Qt6::Core` + `Qt6::Qml`, no display server or `QtQuick` required).

## Layer Dependencies

This layer depends on:

- **URI:** `https://git.yoctoproject.org/poky` (`scarthgap`) or `openembedded-core` + `bitbake` + `meta-yocto` (`wrynose`)
- **URI:** `https://code.qt.io/yocto/meta-qt6.git` (Qt **6.8+**, e.g. branch `6.8` for `scarthgap`, `6.12` for `wrynose`)
- **URI:** `https://git.openembedded.org/meta-openembedded` (`meta-oe` and `meta-python`, required by `meta-qt6`)

`meta-qmltui` includes a standalone `utf8proc` recipe (`recipes-support/utf8proc/utf8proc_2.11.3.bb`, `MIT & Unicode-DFS-2015`) so `qmltui` always links against a shared system `utf8proc` without `FetchContent`.

**Supported Yocto LTS series (`LAYERSERIES_COMPAT`):** `scarthgap` (5.0 LTS) and `wrynose` (6.0 LTS).

## Quickstart with `kas`

Build a minimal headless `qemux86-64` image with SSH (`dropbear`), `qmltui`, `qmltui_gallery`, and the `qmltui-template` starter app (`my_app`):

```sh
# Yocto 5.0 LTS (Scarthgap + Qt 6.8)
kas-container build kas/scarthgap-qemux86-64.yml

# Yocto 6.0 LTS (Wrynose + Qt 6.12)
kas-container build kas/wrynose-qemux86-64.yml
```

Boot the image in QEMU (`kas-container shell kas/scarthgap-qemux86-64.yml -c "runqemu nographic"`) and run `qmltui_gallery` or `my_app` directly on the serial console or over SSH.

## Adding `meta-qmltui` to an Existing Build

1. Clone `meta-qmltui` alongside `meta-qt6` and `meta-openembedded`, then register it:

   ```sh
   bitbake-layers add-layer /path/to/meta-qmltui
   ```

2. Install QmlTui into your image:

   ```bitbake
   IMAGE_INSTALL:append = " qmltui"
   ```

3. *(Optional)* Enable optional features via `PACKAGECONFIG`:

   ```bitbake
   # Build and install qmltui_gallery into the qmltui-examples package:
   PACKAGECONFIG:append:pn-qmltui = " examples"

   # Enable QmlTui.Image (requires Qt6::Gui and Qt6::Network):
   PACKAGECONFIG:append:pn-qmltui = " image"

   # Disable Qt6::QmlPrivate usage (public Qt6::Core + Qt6::Qml ABI only):
   PACKAGECONFIG:remove:pn-qmltui = "private-qt"
   ```

## Opt-In Headless `meta-qt6` Configuration

`meta-qmltui` intentionally does **not** ship a `qtbase` `.bbappend` so images that combine a Qt Quick display GUI with a QmlTui SSH/serial service console are untouched.

For GPU-less / headless boards, opt into the included fragment from `conf/local.conf` or your distro configuration:

```bitbake
require conf/distro/include/qmltui-headless-qt6.inc
```

This removes `x11`, `wayland`, `vulkan`, and `opengl` from `DISTRO_FEATURES` (causing `meta-qt6`'s `qtbase` to select `no-opengl` and omit GPU/display backends) and trims `widgets`, `accessibility`, `libinput`, and `xkbcommon` while keeping `meta-qt6`'s `qtdeclarative` dependencies intact.

## Packaging Your Own QmlTui Application

Applications based on **[`qmltui/template`](https://github.com/qmltui/template)** cross-compile cleanly with `inherit qt6-cmake` (desktop runtime bundling via `MY_APP_DEPLOY_RUNTIME` disables itself automatically when `CMAKE_CROSSCOMPILING` is true). See [`recipes-example/qmltui-template/qmltui-template_git.bb`](recipes-example/qmltui-template/qmltui-template_git.bb) for a complete example:

```bitbake
inherit qt6-cmake

DEPENDS = "qtbase qtdeclarative qtdeclarative-native qmltui"
RDEPENDS:${PN} += "qmltui"

EXTRA_OECMAKE += " \
    -DBUILD_TESTING=OFF \
    -DMY_APP_DEPLOY_RUNTIME=OFF \
    -DCMAKE_SKIP_RPATH=ON \
"
```

## Overriding `SRCREV` or Using a Custom Fork

`qmltui_git.bb` pins a deterministic `SRCREV` by default (required for offline `BB_NO_NETWORK` builds and `sstate` caching), using weak `??=` assignments so you can override the revision, branch, or repository URL from `local.conf` or a `.bbappend`:

```bitbake
# Track a newer commit or custom fork without modifying meta-qmltui:
QMLTUI_GIT_URI:pn-qmltui = "git://github.com/your-org/qmltui.git;protocol=https"
SRCBRANCH:pn-qmltui = "main"
SRCREV:pn-qmltui = "<commit-sha>"
```

## Licensing & SPDX Compliance

- **Layer metadata** (recipes, `conf/`, `kas/`, documentation): **MIT** (see [`LICENSE`](LICENSE)).
- **`qmltui` library recipe**: **`LGPL-3.0-only`** (linking `meta-qmltui`'s shared `utf8proc` and `meta-qt6`).
- **`utf8proc` support recipe**: **`MIT & Unicode-DFS-2015`**.
- **`qmltui-template` example recipe**: **`BSD-3-Clause`**.

Both `kas/` configurations enable `INHERIT += "create-spdx"` and `COPY_LIC_MANIFEST = "1"` so Yocto generates SPDX SBOMs and license manifests automatically. See the [QmlTui Deployment & LGPL-3.0 Compliance Guide](https://qmltui.github.io/guides/deployment) for LGPLv3 requirements on embedded devices (including locked-down hardware / Installation Information and `INCOMPATIBLE_LICENSE` audits).

QmlTui is open source under `LGPL-3.0-only`. If your project requires different licensing terms, please reach out via [GitHub](https://github.com/qmltui/qmltui) (or via the maintainer contact listed on GitHub).

## Roadmap (Phase 2)

Official QmlTui add-on modules (`QmlTui.Charts`, `QmlTui.Markdown`, `QmlTui.PtyView`, and `QmlTui.TVision`) will receive recipes in `meta-qmltui` once those repositories add CMake `install()` and `*Config.cmake` package exports.

## Patches & Maintainer

- **Maintainer:** Yosri Ayed (<https://github.com/qmltui/meta-qmltui>)
- **Submitting patches:** Submit pull requests or patches via GitHub Issues / Pull Requests at <https://github.com/qmltui/meta-qmltui>. Contributions to layer metadata are accepted under the MIT license.
