noinst_LIBRARIES = libcorba.a

libcorba_a_SOURCES = perms.cc beancounter.cc


INCLUDES = -I@top_srcdir@/src/bc-corba

CXXFLAGS = -Wall $(OPTIMIZATION) $(CORBA_CFLAGS)


%.cc:  @top_srcdir@/src/idl/%.idl
	omniidl -bcxx -I@top_srcdir@/src/idl -Wbs=.cc -Wbh=.h @top_srcdir@/src/idl/$*.idl

%.hh:  @top_srcdir@/src/idl/%.idl
	omniidl -bcxx -I@top_srcdir@/src/idl -Wbs=.cc -Wbh=.h @top_srcdir@/src/idl/$*.idl

mostlyclean-am:
	-rm -f *.cc *.o core *.h *.a
clean-am:
	-rm -f *.cc *.o core *.h *.a
