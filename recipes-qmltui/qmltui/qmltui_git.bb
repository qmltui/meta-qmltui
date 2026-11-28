require qmltui.inc

PV = "0.6.0+git"

# Pinned to the qmltui main branch commit with QMLTUI_INSTALL and Yocto RPATH
# support. Update SRCREV after pushing new commits, or override from local.conf
# / a .bbappend (for example: SRCREV:pn-qmltui = "<commit-sha>").
SRCREV ??= "cfbf0589ea596f6f23596830dcd819c6396c6867"
