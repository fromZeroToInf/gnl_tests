GNL_DIR = ..

SRC = \
../get_next_line.c \
../get_next_line_utils.c \

SRC_BONUS = \
../get_next_line_bonus.c \
../get_next_line_utils_bonus.c \

TESTS_BONUS = $(wildcard bonus/test_*.c)
BINS_BONUS = $(patsubst bonus/%.c, bin/bonus/%, $(TESTS_BONUS))

TESTS_PRIVATE = $(wildcard private/test_*.c)
TESTS_PUBLIC = $(wildcard public/test_*.c)

BINS_PRIVATE = $(patsubst private/%.c, bin/private/%, $(TESTS_PRIVATE))
BINS_PUBLIC = $(patsubst public/%.c, bin/public/%, $(TESTS_PUBLIC))

CC = cc
BUFFER_SIZE ?= 42
CFLAGS += -Werror -Wall -Wextra -g -D BUFFER_SIZE=$(BUFFER_SIZE) $(EXTRA_FLAGS)

all: $(BINS_PUBLIC)
private: $(BINS_PRIVATE)
bonus: $(BINS_BONUS)

tests.o: tests.c tests.h
	$(CC) $(CFLAGS) -c $< -o $@

bin/public/test_%: public/test_%.c tests.o tests.h $(SRC)
	mkdir -p $(dir $@)
	rm -f $@
	$(CC) $(CFLAGS) $< tests.o $(SRC) -o $@


bin/bonus/test_%: bonus/test_%.c tests.o tests.h $(SRC_BONUS)
	mkdir -p $(dir $@)
	rm -f $@
	$(CC) $(CFLAGS) $< tests.o $(SRC_BONUS) -o $@

bin/private/test_%: private/test_%.c tests.o tests.h $(SRC)
	mkdir -p $(dir $@)
	rm -f $@
	$(CC) $(CFLAGS) $< tests.o $(SRC) -o $@

clean:
	rm -rf bin

fclean: clean
	rm -f tests.o

.PHONY: all private clean fclean
