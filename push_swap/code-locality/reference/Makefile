NAME = push_swap
CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic-errors
CPPFLAGS = -I../libft/include
SRCS = main.c input.c plan.c
OBJS = $(SRCS:%.c=build/%.o)
DEPS = $(OBJS:.o=.d)
LIBFT = ../libft/libft.a
LIBFT_INPUTS = $(wildcard ../libft/src/*.c ../libft/src/*.h \
                          ../libft/include/*.h) ../libft/Makefile

.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $^ -o $@

$(LIBFT): $(LIBFT_INPUTS)
	$(MAKE) -C ../libft

build/%.o: %.c Makefile
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf build
	$(MAKE) -C ../libft mostlyclean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C ../libft fclean

re:
	$(MAKE) fclean
	$(MAKE) all

-include $(DEPS)
