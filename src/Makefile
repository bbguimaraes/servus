CPPFLAGS = \
	-I ../external/include/ \
	-D _POSIX_SOURCE \
	-D STRATA_IS_POSIX
CFLAGS = -std=c17 -O2 -g3 -Wall -Wextra -Wpedantic -Wconversion
LDFLAGS = \
	-L ../external/strata/src/
LDLIBS = \
	$(shell pkg-config --libs lua) \
	$(shell pkg-config --libs libnotify) \
	-lstrata
OUTPUT_OPTION = -MMD -MP -o $@

OBJECTS = \
	lua.o \
	main.o \
	server.o

.PHONY: all clean
all: servus
servus: \
	$(OBJECTS)
	$(LINK.C) -o $@ $^ $(LDLIBS)
clean:
	rm -f servus $(OBJECTS) $(OBJECTS:.o=.d)
