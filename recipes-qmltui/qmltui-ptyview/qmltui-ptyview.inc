SUMMARY = "Embedded Unix PTY terminal viewport add-on for QmlTui"
DESCRIPTION = "QmlTui.PtyView hosts interactive Unix child processes inside a \
retained-mode QmlTui viewport backed by POSIX openpty and libvterm."
HOMEPAGE = "https://github.com/qmltui/ptyview"
SECTION = "libs"

LICENSE = "BSD-3-Clause"
LIC_FILES_CHKSUM = "file://LICENSES/BSD-3-Clause.txt;md5=71f739ef75581cae312e8c711bcdab16"

inherit qt6-cmake pkgconfig

DEPENDS = " \
    qtbase \
    qtdeclarative \
    qtdeclarative-native \
    qmltui \
    libvterm \
"

QMLTUI_PTYVIEW_GIT_URI ??= "git://github.com/qmltui/ptyview.git;protocol=https"
SRCBRANCH ??= "main"

SRC_URI = "${QMLTUI_PTYVIEW_GIT_URI};branch=${SRCBRANCH};destsuffix=${BP}"

QMLTUI_REL_QMLDIR = "${@os.path.relpath(d.getVar('QT6_INSTALL_QMLDIR'), d.getVar('prefix') + '/')}"

PACKAGECONFIG ??= ""
PACKAGECONFIG[examples] = "-DQMLTUI_PTYVIEW_BUILD_EXAMPLES=ON,-DQMLTUI_PTYVIEW_BUILD_EXAMPLES=OFF"

EXTRA_OECMAKE += " \
    -DQMLTUI_USE_INSTALLED=ON \
    -DQMLTUI_PTYVIEW_USE_SYSTEM_LIBVTERM=ON \
    -DQMLTUI_PTYVIEW_INSTALL=ON \
    -DQMLTUI_PTYVIEW_BUILD_TESTS=OFF \
    -DQMLTUI_INSTALL_QMLDIR:STRING=${QMLTUI_REL_QMLDIR} \
    -DCMAKE_SKIP_RPATH=ON \
"

PACKAGES =+ "${PN}-examples"

FILES:${PN} += " \
    ${QT6_INSTALL_QMLDIR}/QmlTui/PtyView/qmldir \
    ${QT6_INSTALL_QMLDIR}/QmlTui/PtyView/libQmlTuiPtyViewplugin.so \
"

FILES:${PN}-dev += " \
    ${QT6_INSTALL_QMLDIR}/QmlTui/PtyView/*.qmltypes \
"

FILES:${PN}-examples = " \
    ${bindir}/ptyview_hello \
"

RDEPENDS:${PN} += "qmltui"
RDEPENDS:${PN}-examples += "${PN}"
