# Opt-in headless Qt 6 configuration for embedded boards without a display or GPU.
#
# Include this file from conf/local.conf or your distro configuration via:
#   require conf/distro/include/qmltui-headless-qt6.inc
#
# meta-qmltui intentionally does not ship a qtbase .bbappend so images that run
# both a Qt Quick display GUI and a QmlTui SSH/serial console are unaffected.

DISTRO_FEATURES:remove = "x11 wayland vulkan"

# Strip display-server, OpenGL/GLES, and QtWidgets backends from qtbase while
# keeping the minimal/offscreen QPA plugins expected by meta-qt6's qtdeclarative.
PACKAGECONFIG:remove:pn-qtbase = "x11 wayland vulkan gles2 gl widgets"
PACKAGECONFIG:append:pn-qtbase = " minimal offscreen"
