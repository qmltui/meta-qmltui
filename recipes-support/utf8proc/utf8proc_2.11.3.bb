SUMMARY = "Clean C library for processing UTF-8 Unicode data"
HOMEPAGE = "https://juliastrings.github.io/utf8proc/"
SECTION = "libs"

LICENSE = "MIT & Unicode-DFS-2015"
LIC_FILES_CHKSUM = "file://LICENSE.md;md5=96d5a3ba306e0f24fb289427af484408"

SRC_URI = "https://github.com/JuliaStrings/utf8proc/archive/refs/tags/v${PV}.tar.gz;downloadfilename=${BP}.tar.gz"
SRC_URI[sha256sum] = "abfed50b6d4da51345713661370290f4f4747263ee73dc90356299dfc7990c78"

inherit cmake

EXTRA_OECMAKE += " \
    -DBUILD_SHARED_LIBS=ON \
    -DUTF8PROC_INSTALL=ON \
    -DUTF8PROC_ENABLE_TESTING=OFF \
    -DCMAKE_SKIP_RPATH=ON \
"

BBCLASSEXTEND = "native nativesdk"
