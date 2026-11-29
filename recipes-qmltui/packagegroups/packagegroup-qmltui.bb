SUMMARY = "QmlTui runtime and official add-on package groups"
LICENSE = "MIT"

# Avoid allarch because debian.bbclass dynamically renames single-library
# add-on packages (e.g. qmltui-charts -> libqmltuicharts0.6).
PACKAGE_ARCH = "${TUNE_PKGARCH}"

inherit packagegroup

PACKAGES = " \
    ${PN} \
    ${PN}-addons \
"

RDEPENDS:${PN} = " \
    qmltui \
"

RDEPENDS:${PN}-addons = " \
    qmltui \
    qmltui-charts \
    qmltui-markdown \
    qmltui-ptyview \
    qmltui-tvision \
"
