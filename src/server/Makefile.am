SUBDIRS = types sql modules utils users permissions

bin_PROGRAMS = server 

server_SOURCES = server.cc

INCLUDES =  -I../common -I../ -I../bc-corba -I@top_srcdir@/src/server/include
#CXXFLAGS = $(CXXFLAGS) -Wno-ctor-dtor-privacy
LDFLAGS = -export-dynamic


LDADD = \
modules/libmodules.a \
permissions/libpermissions.a \
users/libusers.a \
types/libtypes.a \
sql/libsql.a \
utils/libutils.a \
../bc-corba/libcorba.a \
$(XML_LIBS) \
$(SQL_LIBS) \
$(CORBA_LIBS) 