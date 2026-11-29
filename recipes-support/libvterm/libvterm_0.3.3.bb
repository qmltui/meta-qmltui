SUMMARY = "Abstract VT220/Xterm/ECMA-48 terminal emulation C library"
HOMEPAGE = "https://www.leonerd.org.uk/code/libvterm/"
SECTION = "libs"

LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://LICENSE;md5=be5681ffe0dc58ccc9756bc6260fe0cd"

SRC_URI = "https://www.leonerd.org.uk/code/libvterm/libvterm-${PV}.tar.gz"
SRC_URI[sha256sum] = "09156f43dd2128bd347cbeebe50d9a571d32c64e0cf18d211197946aff7226e0"

inherit pkgconfig

# Upstream's release tarball ships all generated .inc tables pre-built and uses
# a small Makefile driven by host libtool with a hardcoded -rpath $(LIBDIR).
# Compile the 9 C99 sources directly with the OE toolchain to avoid host libtool
# and standard-rpath QA issues while preserving upstream's libvterm.so.0 ABI.
do_compile() {
    for src in encoding keyboard mouse parser pen screen state unicode vterm; do
        ${CC} ${CPPFLAGS} ${CFLAGS} -fPIC -std=c99 -I${S}/include -c ${S}/src/${src}.c -o ${B}/${src}.o
    done
    ${CC} ${LDFLAGS} -shared -Wl,-soname,libvterm.so.0 \
        -o ${B}/libvterm.so.0.0.0 \
        ${B}/encoding.o ${B}/keyboard.o ${B}/mouse.o ${B}/parser.o \
        ${B}/pen.o ${B}/screen.o ${B}/state.o ${B}/unicode.o ${B}/vterm.o
}

do_install() {
    install -d ${D}${libdir}/pkgconfig ${D}${includedir}
    install -m 0755 ${B}/libvterm.so.0.0.0 ${D}${libdir}/libvterm.so.0.0.0
    ln -sf libvterm.so.0.0.0 ${D}${libdir}/libvterm.so.0
    ln -sf libvterm.so.0.0.0 ${D}${libdir}/libvterm.so
    install -m 0644 ${S}/include/vterm.h ${S}/include/vterm_keycodes.h ${D}${includedir}/
    sed -e "s,@INCDIR@,${includedir},g" \
        -e "s,@LIBDIR@,${libdir},g" \
        -e "s,@VERSION@,${PV},g" \
        ${S}/vterm.pc.in > ${D}${libdir}/pkgconfig/vterm.pc
}
