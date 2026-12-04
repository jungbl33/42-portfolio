NAME = push_swap
CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic-errors
CPPFLAGS = -Isrc -I../libft/include
SRCS = src/main.c src/output.c src/bench.c \
       src/input/read_input.c \
       src/input/tokens.c src/input/rank.c src/input/disorder.c \
       src/plan/plan.c \
       src/plan/stack/stack.c src/plan/stack/operations.c \
       src/plan/stack/commands.c \
       src/plan/sorts/small.c src/plan/sorts/simple.c \
       src/plan/sorts/medium.c src/plan/sorts/find_backbone.c \
       src/plan/sorts/best_insertion.c \
       src/plan/sorts/complex.c src/plan/sorts/radix.c
OBJS = $(SRCS:%.c=build/%.o)
DEPS = $(OBJS:.o=.d)
LIBFT = ../libft/libft.a
LIBFT_INPUTS = $(wildcard ../libft/src/*.c ../libft/src/*.h \
                          ../libft/include/*.h) ../libft/Makefile

.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $@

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
