require qmltui.inc

PV = "0.6.0+git"

# Pinned to the qmltui main branch commit with QMLTUI_INSTALL and Yocto RPATH
# support. Update SRCREV after pushing new commits, or override from local.conf
# / a .bbappend (for example: SRCREV:pn-qmltui = "<commit-sha>").
SRCREV ??= "026c21b3f1855c4c4ae7775c6e766be702858a94"
