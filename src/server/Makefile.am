SUBDIRS = types sql modules utils users

bin_PROGRAMS = server

server_SOURCES = server.cc

INCLUDES =  -I../common -I../ -I../bc-corba -I@top_srcdir@/src/server/include
CXXFLAGS = -Wall $(OPTIMIZATION) $(CORBA_CFLAGS) $(XML_CFLAGS)
LDFLAGS = -export-dynamic -lcrypt

LDADD = \
modules/libmodules.a \
utils/libutils.a \
utils/xml/libxmlwrapper.a \
users/libusers.a \
types/libtypes.a \
sql/libsql.a \
../bc-corba/libcorba.a \
$(SQL_LIBS) \
$(XML_LIBS)

#$(SQL_LIBS) \
#$(CORBA_LIBS) 