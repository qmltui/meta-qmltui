SUMMARY = "CommonMark and GFM Markdown rendering add-on for QmlTui"
DESCRIPTION = "QmlTui.Markdown provides CommonMark/GFM parsing via KDE md4qt, \
syntax highlighting, MdDoc, MdView, and MdBlock views for QmlTui terminal applications."
HOMEPAGE = "https://github.com/qmltui/markdown"
SECTION = "libs"

# libQmlTuiMarkdown.so statically links MIT-licensed KDE md4qt.
LICENSE = "BSD-3-Clause & MIT"
LIC_FILES_CHKSUM = " \
    file://LICENSES/BSD-3-Clause.txt;md5=71f739ef75581cae312e8c711bcdab16 \
    file://LICENSES/MIT.txt;md5=7dda4e90ded66ab88b86f76169f28663 \
"

inherit qt6-cmake

DEPENDS = " \
    qtbase \
    qtdeclarative \
    qtdeclarative-native \
    qmltui \
    md4qt \
"

QMLTUI_MARKDOWN_GIT_URI ??= "git://github.com/qmltui/markdown.git;protocol=https"
SRCBRANCH ??= "main"

SRC_URI = "${QMLTUI_MARKDOWN_GIT_URI};branch=${SRCBRANCH};destsuffix=${BP}"

QMLTUI_REL_QMLDIR = "${@os.path.relpath(d.getVar('QT6_INSTALL_QMLDIR'), d.getVar('prefix') + '/')}"

PACKAGECONFIG ??= ""
PACKAGECONFIG[examples] = "-DQMLTUI_MARKDOWN_BUILD_EXAMPLES=ON,-DQMLTUI_MARKDOWN_BUILD_EXAMPLES=OFF"

EXTRA_OECMAKE += " \
    -DQMLTUI_USE_INSTALLED=ON \
    -DQMLTUI_MARKDOWN_USE_SYSTEM_MD4QT=ON \
    -DQMLTUI_MARKDOWN_INSTALL=ON \
    -DQMLTUI_MARKDOWN_BUILD_TESTS=OFF \
    -DQMLTUI_INSTALL_QMLDIR:STRING=${QMLTUI_REL_QMLDIR} \
    -DCMAKE_SKIP_RPATH=ON \
"

PACKAGES =+ "${PN}-examples"

FILES:${PN} += " \
    ${QT6_INSTALL_QMLDIR}/QmlTui/Markdown/qmldir \
    ${QT6_INSTALL_QMLDIR}/QmlTui/Markdown/libQmlTuiMarkdownplugin.so \
    ${QT6_INSTALL_QMLDIR}/QmlTui/Markdown/qml \
"

FILES:${PN}-dev += " \
    ${QT6_INSTALL_QMLDIR}/QmlTui/Markdown/*.qmltypes \
"

FILES:${PN}-examples = " \
    ${bindir}/markdown_hello \
"

RDEPENDS:${PN} += "qmltui"
RDEPENDS:${PN}-examples += "${PN}"
