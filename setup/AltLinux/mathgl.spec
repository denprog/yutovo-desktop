Name: mathgl
Version: 8.0.3
Release: alt1
Summary: Cross-platform library for high quality scientific graphics
Group: Sciences/Mathematics

License: GPLv3
URL: http://mathgl.sourceforge.net
Source0: mathgl-%{version}.tar

BuildRequires: cmake >= 3.12
BuildRequires: gcc-c++
BuildRequires: gettext
BuildRequires: libpng-devel
BuildRequires: zlib-devel

%description
MathGL is a cross-platform library for making high-quality scientific
graphics under Linux and Windows. It provides more than 70 general-purpose
"pure" (not connected with any GUI) plotting functions for 1D, 2D and 3D
data, contour and vector fields, flow and stream lines, pie charts, and
supports PNG, GIF, JPEG and SVG output (via the enabled formats).

This package contains the command-line conversion utilities.

%package -n libmgl8
Summary: MathGL shared library
Group: Sciences/Mathematics
Requires: mathgl-fonts
%description -n libmgl8
Shared library of MathGL, a cross-platform library for making
high-quality scientific graphics.

%package -n libmgl-devel
Summary: Development files for MathGL
Group: Sciences/Mathematics
Requires: libmgl8 = %{version}-%{release}
%description -n libmgl-devel
Development files (headers, CMake import configs) for MathGL,
a cross-platform library for making high-quality scientific graphics.

%package -n mathgl-fonts
Summary: MathGL font files
Group: Sciences/Mathematics
%description -n mathgl-fonts
Bitmap font files used by MathGL for text rendering
(Latin, Cyrillic, Greek and symbols).

%package -n mathgl-fonts-cjk
Summary: MathGL font files for CJK scripts
Group: Sciences/Mathematics
%description -n mathgl-fonts-cjk
Large bitmap font files used by MathGL for Chinese, Japanese and
Korean text rendering (about 0.5 GB installed).

%prep
%setup

%build
cmake -B build \
    -DCMAKE_INSTALL_PREFIX=%{_prefix} \
    -DMathGL_INSTALL_LIB_DIR=%{_libdir} \
    -DMathGL_INSTALL_CMAKE_DIR=%{_libdir}/cmake/mathgl2 \
    -DCMAKE_BUILD_TYPE=Release \
    -Denable-opengl=False \
    -Denable-openmp=False \
    -Denable-mpi=False \
    -Denable-all-docs=False \
    -Denable-all-swig=False \
    -Denable-mgltex=False
cmake --build build --parallel

%install
make -C build install DESTDIR=%{buildroot}

# The CGI web demo is not packaged
rm -f %{buildroot}%{_prefix}/lib/cgi-bin/mgl.cgi
# Static libraries are not packaged
rm -f %{buildroot}%{_libdir}/libmgl.a
# Drop the import-existence checks for targets whose files are not shipped:
# libmgl.a is removed above, mgltask/mglconv live in the mathgl package and
# the cgi demo is dropped; only the shared mgl target is verified
sed -i \
    -e '/list(APPEND _cmake_import_check_targets mgl-static )/d' \
    -e '/list(APPEND _cmake_import_check_targets mgltask )/d' \
    -e '/list(APPEND _cmake_import_check_targets mglconv )/d' \
    -e '/list(APPEND _cmake_import_check_targets mgl.cgi )/d' \
    %{buildroot}%{_libdir}/cmake/mathgl2/MathGLTargets-release.cmake

%find_lang %name

%files -f %name.lang
%doc COPYING COPYING_LGPL ChangeLog.txt AUTHORS
%{_bindir}/mglconv
%{_bindir}/mgltask

%files -n libmgl8
%{_libdir}/libmgl.so.8*

%files -n mathgl-fonts
%dir %{_datadir}/mathgl
%{_datadir}/mathgl/fonts
%exclude %{_datadir}/mathgl/fonts/Noto*CJK.vfmb

%files -n mathgl-fonts-cjk
%{_datadir}/mathgl/fonts/Noto*CJK.vfmb

%files -n libmgl-devel
%{_includedir}/mgl2/
%{_libdir}/libmgl.so
%{_libdir}/cmake/mathgl2/

%changelog
* Sat Nov 28 2026 Denis Gordenin <denprog@altlinux.ru> 8.0.3-alt1
- Initial build for ALT Sisyphus
