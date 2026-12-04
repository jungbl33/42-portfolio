NAME = libft.a
CC = cc
CPPFLAGS = -Iinclude
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic-errors

SRCS = src/char_classify.c \
       src/char_case.c \
       src/memory_ops.c \
       src/memory_scan.c \
       src/string_scan.c \
       src/string_copy.c \
       src/string_edit.c \
       src/string_num.c \
       src/ft_split.c \
       src/fd_io.c \
       src/list_core.c \
       src/list_walk.c
OBJS = $(SRCS:src/%.c=build/%.o)
DEPS = $(OBJS:.o=.d)

.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJS)
	rm -f $@
	$(AR) rcs $@ $^

build/%.o: src/%.c Makefile
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf build

fclean: clean
	rm -f $(NAME)

re:
	$(MAKE) fclean
	$(MAKE) all

-include $(DEPS)
