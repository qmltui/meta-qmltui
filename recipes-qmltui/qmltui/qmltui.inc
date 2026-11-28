SUMMARY = "Retained-mode QML framework for terminal UIs on QCoreApplication"
DESCRIPTION = "QmlTui lets C++17/QML applications render reactive terminal UIs \
using Qt6::Core and Qt6::Qml with no display server or QtQuick dependency."
HOMEPAGE = "https://qmltui.github.io/"
SECTION = "libs"

LICENSE = "LGPL-3.0-only"
LIC_FILES_CHKSUM = "file://LICENSES/LGPL-3.0-only.txt;md5=852ecadc0ac7e6f4d7144d5544a3815b"

inherit qt6-cmake

DEPENDS = " \
    qtbase \
    qtdeclarative \
    qtdeclarative-native \
    utf8proc \
"

QMLTUI_GIT_URI ??= "git://github.com/qmltui/qmltui.git;protocol=https"
SRCBRANCH ??= "main"

# Use destsuffix=${BP} so git checkouts land in ${WORKDIR}/${BP} on scarthgap
# and ${UNPACKDIR}/${BP} on wrynose without overriding S.
SRC_URI = "${QMLTUI_GIT_URI};branch=${SRCBRANCH};destsuffix=${BP}"

# Keep QMLTUI_INSTALL_QMLDIR prefix-relative so QmlTuiConfig.cmake resolves
# QmlTui_QML_IMPORT_PATH inside ${RECIPE_SYSROOT} when cross-compiling consumers.
QMLTUI_REL_QMLDIR = "${@os.path.relpath(d.getVar('QT6_INSTALL_QMLDIR'), d.getVar('prefix') + '/')}"

PACKAGECONFIG ??= "private-qt"
PACKAGECONFIG[private-qt] = "-DQMLTUI_ENABLE_PRIVATE_QT=ON,-DQMLTUI_ENABLE_PRIVATE_QT=OFF"
PACKAGECONFIG[image] = "-DQMLTUI_ENABLE_IMAGE=ON,-DQMLTUI_ENABLE_IMAGE=OFF"
PACKAGECONFIG[examples] = "-DQMLTUI_BUILD_EXAMPLES=ON,-DQMLTUI_BUILD_EXAMPLES=OFF"

EXTRA_OECMAKE += " \
    -DQMLTUI_INSTALL=ON \
    -DQMLTUI_BUILD_TESTS=OFF \
    -DQMLTUI_BUILD_BENCHMARKS=OFF \
    -DQMLTUI_ENABLE_RUNNER=OFF \
    -DQMLTUI_USE_SYSTEM_UTF8PROC=ON \
    -DQMLTUI_INSTALL_QMLDIR:STRING=${QMLTUI_REL_QMLDIR} \
    -DCMAKE_SKIP_RPATH=ON \
"

PACKAGES =+ "${PN}-examples"

FILES:${PN} += " \
    ${QT6_INSTALL_QMLDIR}/QmlTui/qmldir \
    ${QT6_INSTALL_QMLDIR}/QmlTui/libQmlTuiCoreplugin.so \
    ${QT6_INSTALL_QMLDIR}/QmlTui/Controls/qmldir \
    ${QT6_INSTALL_QMLDIR}/QmlTui/Controls/*.qml \
    ${QT6_INSTALL_QMLDIR}/QmlTui/Controls/libQmlTuiControlsplugin.so \
    ${QT6_INSTALL_QMLDIR}/QmlTui/Image/qmldir \
    ${QT6_INSTALL_QMLDIR}/QmlTui/Image/libQmlTuiImageplugin.so \
"

FILES:${PN}-dev += " \
    ${QT6_INSTALL_QMLDIR}/QmlTui/*.qmltypes \
    ${QT6_INSTALL_QMLDIR}/QmlTui/*/*.qmltypes \
"

FILES:${PN}-examples = " \
    ${bindir}/qmltui_gallery \
"

RDEPENDS:${PN} += "qtdeclarative"
RDEPENDS:${PN}-examples += "${PN}"
