noinst_LIBRARIES = libxmlwrapper.a

libxmlwrapper_a_SOURCES = \
event_parser.cc \
init.cc \
node.cc \
node_iterator.cc \
tree_parser.cc

CXXFLAGS = -Wall $(OPTIMIZATION) $(CORBA_CFLAGS)

INCLUDES = -I../../../ -I../../../bc-corba -I@top_srcdir@/src/server