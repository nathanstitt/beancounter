noinst_LIBRARIES = libutils.a

libutils_a_SOURCES =  \
log.cc \
user_cookie.cc \
crypt_pass.cc \
signals.cc

CXXFLAGS = -Wall $(OPTIMIZATION) $(CORBA_CFLAGS)

INCLUDES = -I../../ -I../../bc-corba -I@top_srcdir@/src/server
