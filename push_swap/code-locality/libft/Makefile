NAME = libft.a
CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic-errors
CPPFLAGS = -Iinclude -Isrc
SRCS = src/ft_mem.c src/ft_str.c \
       src/ft_printf.c src/ft_printf_fmt.c src/ft_printf_io.c
OBJS = $(SRCS:src/%.c=build/%.o)
DEPS = $(OBJS:.o=.d)

.PHONY: all clean mostlyclean fclean re

all: $(NAME)

$(NAME): $(OBJS)
	rm -f $(NAME)
	ar rcs $(NAME) $(OBJS)

build/%.o: src/%.c Makefile
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

clean mostlyclean:
	rm -rf build

fclean: clean
	rm -f $(NAME)

re:
	$(MAKE) fclean
	$(MAKE) all

-include $(DEPS)
