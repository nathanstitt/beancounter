SUBDIRS = utils

bin_PROGRAMS = client 

client_SOURCES = client.cc

INCLUDES =  -I../common -I../ -I../bc-corba  -I@top_srcdir@/src/client
#CXXFLAGS = $(CXXFLAGS) -Wno-ctor-dtor-privacy
LDFLAGS = -export-dynamic


LDADD = \
../bc-corba/libcorba.a \
$(CORBA_LIBS) 