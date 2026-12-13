CC = gcc
CPPFLAGS = -Iinclude
LDLIBS = -lreadline

SOURCES = $(wildcard src/*.c)
OBJECTS = $(SOURCES:src/%.c=build/%.o)

output: $(OBJECTS)
	$(CC) $^ -o $@ $(LDLIBS)

build/%.o: src/%.c
	mkdir -p build
	$(CC) $(CPPFLAGS) -MMD -MP -c $< -o $@

-include $(OBJECTS:.o=.d)

.PHONY: clean
clean:
	rm -rf build output
