SUMMARY = "Retained-mode terminal charting and data visualization add-on for QmlTui"
DESCRIPTION = "QmlTui.Charts provides Cartesian charts (Braille and HalfBlock), \
bar/line/area/scatter series, heatmaps, gauges, and streaming ring-buffer models \
for QmlTui terminal applications."
HOMEPAGE = "https://github.com/qmltui/charts"
SECTION = "libs"

LICENSE = "BSD-3-Clause"
LIC_FILES_CHKSUM = "file://LICENSES/BSD-3-Clause.txt;md5=71f739ef75581cae312e8c711bcdab16"

inherit qt6-cmake

DEPENDS = " \
    qtbase \
    qtdeclarative \
    qtdeclarative-native \
    qmltui \
"

QMLTUI_CHARTS_GIT_URI ??= "git://github.com/qmltui/charts.git;protocol=https"
SRCBRANCH ??= "main"

SRC_URI = "${QMLTUI_CHARTS_GIT_URI};branch=${SRCBRANCH};destsuffix=${BP}"

QMLTUI_REL_QMLDIR = "${@os.path.relpath(d.getVar('QT6_INSTALL_QMLDIR'), d.getVar('prefix') + '/')}"

PACKAGECONFIG ??= ""
PACKAGECONFIG[examples] = "-DQMLTUI_CHARTS_BUILD_EXAMPLES=ON,-DQMLTUI_CHARTS_BUILD_EXAMPLES=OFF"

EXTRA_OECMAKE += " \
    -DQMLTUI_USE_INSTALLED=ON \
    -DQMLTUI_CHARTS_INSTALL=ON \
    -DQMLTUI_CHARTS_BUILD_TESTS=OFF \
    -DQMLTUI_INSTALL_QMLDIR:STRING=${QMLTUI_REL_QMLDIR} \
    -DCMAKE_SKIP_RPATH=ON \
"

PACKAGES =+ "${PN}-examples"

FILES:${PN} += " \
    ${QT6_INSTALL_QMLDIR}/QmlTui/Charts/qmldir \
    ${QT6_INSTALL_QMLDIR}/QmlTui/Charts/libQmlTuiChartsplugin.so \
    ${QT6_INSTALL_QMLDIR}/QmlTui/Charts/qml \
"

FILES:${PN}-dev += " \
    ${QT6_INSTALL_QMLDIR}/QmlTui/Charts/*.qmltypes \
"

FILES:${PN}-examples = " \
    ${bindir}/charts_hello \
"

RDEPENDS:${PN} += "qmltui"
RDEPENDS:${PN}-examples += "${PN}"
