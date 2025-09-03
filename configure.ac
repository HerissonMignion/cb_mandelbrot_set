
AC_INIT([cb_mandelbrot_set], [1.0])
AM_INIT_AUTOMAKE([foreign])
AC_PROG_CXX

[FLTK_CFLAGS=$(fltk-config --cxxflags)]
[FLTK_LDADD=$(fltk-config --ldflags)]

AC_SUBST([FLTK_CFLAGS])
AC_SUBST([FLTK_LDADD])
AC_CONFIG_FILES([
	Makefile
	src/Makefile
])

AC_OUTPUT



