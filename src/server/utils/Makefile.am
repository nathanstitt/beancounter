noinst_LIBRARIES = libutils.a

libutils_a_SOURCES =  \
log.cc \
user_cookie.cc \
crypt_pass.cc \
config_file.cc \
config_ptr.cc \
signals.cc

SUBDIRS = xml

CXXFLAGS = -Wall $(OPTIMIZATION) $(CORBA_CFLAGS)

INCLUDES = -I../../ -I../../bc-corba -I@top_srcdir@/src/server
