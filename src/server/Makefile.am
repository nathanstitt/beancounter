SUBDIRS = types sql modules

bin_PROGRAMS = server 

server_SOURCES = server.cc

INCLUDES =  -I../common -I../ -I../bc-corba -I@top_srcdir@/src/server/include
#CXXFLAGS = $(CXXFLAGS) -Wno-ctor-dtor-privacy
LDFLAGS = -export-dynamic


LDADD = \
modules/libmodules.a \
sql/libsql.a \
types/libtypes.a \
../bc-corba/libcorba.a \
$(XML_LIBS) \
$(SQL_LIBS) \
$(CORBA_LIBS) 


