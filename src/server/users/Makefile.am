noinst_LIBRARIES = libusers.a

libusers_a_SOURCES =  \
user.cc \
group.cc \
groups_cache.cc \
current_user.cc \
login.cc \
permissions_cache.cc \
permission.cc \
manufacture.cc


CXXFLAGS = -Wall $(OPTIMIZATION) $(CORBA_CFLAGS)

INCLUDES = -I../../ -I../../bc-corba -I@top_srcdir@/src/server
