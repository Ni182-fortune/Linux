OUT := main
SRCS := $(wildcard *.c);
OBJS := $(patsubst %.c,%.o,$(SRCS))
COM_OP := -g -Wall
CC := gcc

$(OUT): $(OBJS)
	$(CC) $^ -o $@
%.o : %.c %.h
	$(CC) -c $< -o $@ $(COM_OP)

.PHONY: clean rebuild
clean :
	rm $(OUT) $(OBJS)
rebuild :
	clean $(OUT)


