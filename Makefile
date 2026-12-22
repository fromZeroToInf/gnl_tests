GNL_DIR = ..

SRC = \
../get_next_line.c \
../get_next_line_utils.c \

TESTS_PRIVATE = $(wildcard private/test_*.c)
TESTS_PUBLIC = $(wildcard public/test_*.c)

BINS_PRIVATE = $(patsubst private/%.c, bin/private/%, $(TESTS_PRIVATE))
BINS_PUBLIC = $(patsubst public/%.c, bin/public/%, $(TESTS_PUBLIC))

CC = cc
CFLAGS += -Werror -Wall -Wextra -g

all: $(BINS_PUBLIC)

private: $(BINS_PRIVATE)

tests.o: tests.c tests.h
	$(CC) $(CFLAGS) -c $< -o $@

bin/public/test_%: public/test_%.c tests.c tests.h $(SRC)
	mkdir -p $(dir $@)
	rm -f $@
	$(CC) $(CFLAGS) $< tests.o $(SRC) -o $@

bin/private/test_%: private/test_%.c tests.o tests.h $(SRC)
	mkdir -p $(dir $@)
	rm -f $@
	$(CC) $(CFLAGS) $< tests.o $(SRC) -o $@

clean:
	rm -rf bin

fclean: clean
	rm -f tests.o

.PHONY: all private clean fclean
