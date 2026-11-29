SUMMARY = "Qt/C++17 CommonMark and GFM Markdown parser library (KDE md4qt)"
HOMEPAGE = "https://github.com/KDE/md4qt"
SECTION = "libs"

LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://LICENSES/MIT.txt;md5=7dda4e90ded66ab88b86f76169f28663"

inherit qt6-cmake

DEPENDS = "qtbase"

PV = "5.1.3+git"

SRCBRANCH ??= "master"
SRCREV ??= "1a878810adeeb534de4de395f4951edd54ab6072"

# Use destsuffix=${BP} so git checkouts land in ${WORKDIR}/${BP} on scarthgap
# and ${UNPACKDIR}/${BP} on wrynose without overriding S.
SRC_URI = "git://github.com/KDE/md4qt.git;protocol=https;branch=${SRCBRANCH};destsuffix=${BP}"

# Upstream md4qt builds a static library (libmd4qt.a); compile with -fPIC so
# shared consumers such as qmltui-markdown can link it cleanly.
EXTRA_OECMAKE += " \
    -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
    -DBUILD_MD4QT_TESTS=OFF \
    -DBUILD_MD4QT_BENCHMARK=OFF \
    -DBUILD_MD2HTML_APP=OFF \
    -DBUILD_MD2QDOC_APP=OFF \
    -DINSTALL_MD4QT=ON \
"

# Static-only library: ${PN} contains no runtime files, only -dev and -staticdev.
RDEPENDS:${PN}-dev = ""
