subdirs = src

.PHONY: all clean subdirs
all clean:
	for x in $(subdirs); do \
		$(MAKE) -C $$x $@; \
	done
