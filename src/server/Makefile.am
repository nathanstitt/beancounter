SUBDIRS = types sql modules utils users

bin_PROGRAMS = server 

server_SOURCES = server.cc

INCLUDES =  -I../common -I../ -I../bc-corba -I@top_srcdir@/src/server/include
#CXXFLAGS = $(CXXFLAGS) -Wno-ctor-dtor-privacy
LDFLAGS = -export-dynamic -lcrypt

LDADD = \
modules/libmodules.a \
users/libusers.a \
types/libtypes.a \
sql/libsql.a \
utils/libutils.a \
../bc-corba/libcorba.a \
$(SQL_LIBS) 

#$(XML_LIBS) \
#$(SQL_LIBS) \
#$(CORBA_LIBS) 