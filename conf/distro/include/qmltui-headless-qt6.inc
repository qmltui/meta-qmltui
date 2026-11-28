# Opt-in headless Qt 6 configuration for embedded boards without a display or GPU.
#
# Include this file from conf/local.conf or your distro configuration via:
#   require conf/distro/include/qmltui-headless-qt6.inc
#
# meta-qmltui intentionally does not ship a qtbase .bbappend so images that run
# both a Qt Quick display GUI and a QmlTui SSH/serial console are unaffected.

# Removing x11/wayland/vulkan/opengl causes meta-qt6's qtbase recipe to select
# no-opengl and omit xcb, wayland, vulkan, gl, gles2, eglfs, kms, and gbm.
DISTRO_FEATURES:remove = "x11 wayland vulkan opengl"

# Trim extra desktop/input GUI features while keeping qtbase's core gui library
# enabled for meta-qt6's qtdeclarative / qtsvg / qtshadertools dependencies.
PACKAGECONFIG:remove:pn-qtbase = "widgets accessibility libinput xkbcommon"
