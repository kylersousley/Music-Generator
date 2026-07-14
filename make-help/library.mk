CXX := g++
CXXFLAGS := -Wall -I ../include -std=c++20
DEPENDFLAGS := -MMD -MP

SOURCES := $(wildcard *.cpp)
OBJECTS := $(patsubst %.cpp,%.o,$(SOURCES))
DEPENDS := $(patsubst %.cpp,%.d,$(SOURCES))
HEADERS := $(wildcard *.h)
INSTALLED_HEADERS := $(patsubst %.h,../include/%.h,$(HEADERS))

all: lib$(LIBRARY).a

lib$(LIBRARY).a: $(OBJECTS)
	ar crus $@ $?

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(DEPENDFLAGS) -o $@ -c $<

-include $(DEPENDS)

install: ../lib/lib$(LIBRARY).a $(INSTALLED_HEADERS)

../lib/%.a: %.a
	cp $< $@

../include/%.h: %.h
	cp $< $@

clean:
	-rm -f *.o lib$(LIBRARY).a *.d