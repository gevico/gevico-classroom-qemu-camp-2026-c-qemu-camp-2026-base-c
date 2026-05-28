CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude

TARGET = 20_mybash
OBJS = obj/mybash/main.o obj/myfile/myfile.o obj/mysed/mysed.o \
	obj/mywc/mywc.o obj/mytrans/mytrans.o obj/mytrans/myhash.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

obj/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf obj $(TARGET)

.PHONY: all clean
