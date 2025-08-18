CFLAGS = -std=c17 -O2 -g3 -Wall -Wextra -Wpedantic -Wconversion
OUTPUT_OPTION = -MMD -MP -o $@

OBJECTS = \
	main.o

.PHONY: all clean
all: servus
servus: \
	$(OBJECTS)
	$(LINK.C) -o $@ $^ $(LDLIBS)
clean:
	rm -f servus $(OBJECTS) $(OBJECTS:.o=.d)
