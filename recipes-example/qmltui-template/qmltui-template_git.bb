SUMMARY = "Starter QmlTui C++17/QML terminal application template"
HOMEPAGE = "https://github.com/qmltui/template"
SECTION = "console/utils"

LICENSE = "BSD-3-Clause"
LIC_FILES_CHKSUM = "file://LICENSE;md5=404c4961d62a4c593a1213eb62f36720"

inherit qt6-cmake

DEPENDS = " \
    qtbase \
    qtdeclarative \
    qtdeclarative-native \
    qmltui \
"

QMLTUI_TEMPLATE_GIT_URI ??= "git://github.com/qmltui/template.git;protocol=https"
SRCBRANCH ??= "main"
PV = "0.1.0+git"
SRCREV ??= "533e630f13f682b76b2e35d818091ca817dc0f8c"

SRC_URI = "${QMLTUI_TEMPLATE_GIT_URI};branch=${SRCBRANCH};destsuffix=${BP}"

EXTRA_OECMAKE += " \
    -DBUILD_TESTING=OFF \
    -DMY_APP_DEPLOY_RUNTIME=OFF \
    -DCMAKE_SKIP_RPATH=ON \
"

FILES:${PN} += " \
    ${datadir}/licenses \
"

RDEPENDS:${PN} += "qmltui"
