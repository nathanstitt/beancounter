SUBDIRS = types

bin_PROGRAMS = server 

server_SOURCES = server.cc

INCLUDES =  -I../common -I../ -I../bc-corba -I@top_srcdir@/src/server/include
#CXXFLAGS = -Wall -Wno-ctor-dtor-privacy $(OPTIMIZATION) $(XML_CFLAGS) $(SQL_CFLAGS) $(CORBA_CFLAGS)
LDFLAGS = -export-dynamic


LDADD = \
types/libtypes.a \
../bc-corba/libcorba.a \
$(XML_LIBS) \
$(SQL_LIBS) \
$(CORBA_LIBS) 


