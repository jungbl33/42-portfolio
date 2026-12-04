NAME = libftprintf.a
CC = cc
CPPFLAGS = -Iinclude -Isrc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic-errors

SRCS = src/ft_printf.c src/ft_printf_fmt.c src/ft_printf_io.c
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
