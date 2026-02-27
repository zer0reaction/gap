CC = gcc
CFLAGS = -Wall -Wextra -fsanitize=address

.DEFAULT_GOAL := gap
.PHONY: clean

gap: gap.c
	${CC} ${CFLAGS} -o gap gap.c

clean:
	rm -f gap
