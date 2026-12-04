srcdir = .
SHELL = /usr/bin/env bash

LIBFT_DIR = $(srcdir)/libft
SUB_DIRS = $(LIBFT_DIR)
SUB_MCLEAN = $(addsuffix _mclean, $(SUB_DIRS))
SUB_CLEAN = $(addsuffix _clean, $(SUB_DIRS))
SUB_FCLEAN = $(addsuffix _fclean, $(SUB_DIRS))
SRC_DIR = $(srcdir)/src
INC_DIR = $(srcdir)/include

SRCS = $(addprefix $(SRC_DIR)/, \
       main.c \
       rank.c \
       disorder.c \
       adaptive.c \
       benchmark.c \
       sort/helper.c \
       sort/exact.c \
       sort/simple.c \
       sort/medium/medium.c \
       sort/medium/reinsert.c \
       sort/complex/complex.c \
       sort/complex/radix.c \
       stack/stack.c \
       stack/query.c \
       stack/reorder.c \
       stack/push.c \
       op/op.c \
       op/log.c \
       op/dispatch.c \
       options.c \
       input.c \
       )

OUT_DIR = .
LIB_DIR = lib
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
DEP_DIR = $(BUILD_DIR)/dep
ASM_DIR = $(BUILD_DIR)/asm
LIBFT_BUILD_DIR = $(BUILD_DIR)/libft

CONFIG = config.mk
NAME = $(OUT_DIR)/push_swap
LIBFT = $(LIB_DIR)/libft.a
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS = $(SRCS:$(SRC_DIR)/%.c=$(DEP_DIR)/%.d)
ASMS = $(SRCS:$(SRC_DIR)/%.c=$(ASM_DIR)/%.s)
TEST_DIR = $(srcdir)/tests
TEST_BUILD_DIR = $(BUILD_DIR)/tests
CHECK_HEADERS = $(INC_DIR)/ps_adaptive.h \
                  $(INC_DIR)/ps_benchmark.h \
                  $(INC_DIR)/ps_disorder.h \
                  $(INC_DIR)/ps_input.h \
                  $(INC_DIR)/ps_op.h \
                  $(INC_DIR)/ps_options.h \
                  $(INC_DIR)/ps_rank.h \
                  $(INC_DIR)/ps_sort.h \
                  $(INC_DIR)/ps_stack.h \
                  $(LIBFT_DIR)/include/ft_printf.h \
                  $(LIBFT_DIR)/include/ftctype.h \
                  $(LIBFT_DIR)/include/ftcustom.h \
                  $(LIBFT_DIR)/include/ftllist.h \
                  $(LIBFT_DIR)/include/ftstdlib.h \
                  $(LIBFT_DIR)/include/ftstring.h \
                  $(SRC_DIR)/rank_internal.h \
                  $(SRC_DIR)/op/op_internal.h \
                  $(SRC_DIR)/sort/complex/complex_internal.h \
                  $(SRC_DIR)/sort/medium/medium_internal.h \
                  $(SRC_DIR)/sort/sort_internal.h \
                  $(SRC_DIR)/stack/stack_internal.h \
                  $(SRC_DIR)/stack/stack_mutation.h \
                  $(TEST_DIR)/disorder_test.h \
                  $(TEST_DIR)/operation_test.h \
                  $(TEST_DIR)/preprocess_test.h \
                  $(TEST_DIR)/stack_test.h
DISORDER_TEST = $(TEST_BUILD_DIR)/disorder_test
DISORDER_TEST_HEADERS = $(TEST_DIR)/disorder_test.h \
                        $(INC_DIR)/ps_adaptive.h \
                        $(INC_DIR)/ps_disorder.h \
                        $(INC_DIR)/ps_options.h
DISORDER_TEST_SRCS = $(TEST_DIR)/disorder_test.c \
                     $(TEST_DIR)/disorder_oracle.c \
                     $(TEST_DIR)/disorder_fixed.c \
                     $(TEST_DIR)/disorder_random.c \
                     $(SRC_DIR)/disorder.c $(SRC_DIR)/adaptive.c
STACK_TEST = $(TEST_BUILD_DIR)/stack_test
STACK_TEST_HEADERS = $(TEST_DIR)/stack_test.h $(INC_DIR)/ps_stack.h
STACK_TEST_SRCS = $(TEST_DIR)/stack_test.c \
                  $(TEST_DIR)/stack_invariants.c \
                  $(TEST_DIR)/stack_cases.c \
                  $(TEST_DIR)/stack_failure.c $(TEST_DIR)/stack_queries.c \
                  $(SRC_DIR)/stack/stack.c $(SRC_DIR)/stack/query.c
OPERATION_TEST = $(TEST_BUILD_DIR)/operation_test
OPERATION_TEST_HEADERS = $(TEST_DIR)/operation_test.h \
                         $(INC_DIR)/ps_op.h $(INC_DIR)/ps_stack.h \
                         $(SRC_DIR)/op/op_internal.h
OPERATION_TEST_SRCS = $(TEST_DIR)/operation_test.c \
                      $(TEST_DIR)/operation_model.c \
                      $(TEST_DIR)/operation_verify.c \
                      $(TEST_DIR)/operation_matrix.c \
                      $(TEST_DIR)/operation_random.c $(SRC_DIR)/stack/stack.c \
                      $(SRC_DIR)/stack/reorder.c $(SRC_DIR)/stack/push.c \
                       $(SRC_DIR)/op/dispatch.c
PREPROCESS_TEST = $(TEST_BUILD_DIR)/preprocess_test
PREPROCESS_TEST_HEADERS = $(TEST_DIR)/preprocess_test.h \
                          $(INC_DIR)/ps_input.h $(INC_DIR)/ps_options.h \
                          $(INC_DIR)/ps_rank.h
PREPROCESS_TEST_SRCS = $(TEST_DIR)/preprocess_test.c \
                       $(TEST_DIR)/options_valid.c \
                       $(TEST_DIR)/options_failure.c \
                       $(TEST_DIR)/input_valid.c \
                       $(TEST_DIR)/input_failure.c \
                       $(TEST_DIR)/rank_fixed.c $(TEST_DIR)/rank_random.c \
                       $(SRC_DIR)/options.c $(SRC_DIR)/input.c \
                       $(SRC_DIR)/rank.c
CHECKER ?= ./checker_linux
CHECKER_TEST = $(TEST_DIR)/checker_operation_test.sh
RUNTIME_TEST = $(TEST_DIR)/runtime_test.sh
OBJ_DIRS = $(sort $(dir $(OBJS)))
DEP_DIRS = $(sort $(dir $(DEPS)))
ASM_DIRS = $(sort $(dir $(ASMS)))

CC = cc
CPPFLAGS = -I$(INC_DIR) -I$(LIBFT_DIR)/include
CFLAGS = -Wall -Wextra -Werror
DEPFLAGS = -MMD -MP
LDFLAGS =
LDLIBS =

CFLAGS_ALL = $(CPPFLAGS) $(CFLAGS) $(DEPFLAGS)

RM = rm -f

PREFIX ?= /usr/local
BINDIR ?= $(PREFIX)/bin
DESTDIR ?=
INSTALL ?= install
INSTALL_PROGRAM ?= $(INSTALL) -m 0755
INSTALL_DIR ?= $(INSTALL) -d

-include $(CONFIG)

.PHONY: all
all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) | $(OUT_DIR)
	$(CC) $(LDFLAGS) $(OBJS) $(LIBFT) $(LDLIBS) -o $@

.PHONY: subdirs $(SUB_DIRS)
subdirs: $(SUB_DIRS)
$(SUB_DIRS):
	$(MAKE) -C $@ BUILD_DIR=$(abspath $(LIBFT_BUILD_DIR)) OUT_DIR=$(abspath $(LIB_DIR))
$(LIBFT): $(LIBFT_DIR) | $(LIB_DIR)

$(OBJ_DIRS) $(DEP_DIRS) $(ASM_DIRS) $(TEST_BUILD_DIR) $(OUT_DIR) $(LIB_DIR):
	mkdir -p $@

$(OBJS): | $(OBJ_DIRS) $(DEP_DIRS)
$(ASMS): | $(ASM_DIRS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS_ALL) -MF $(DEP_DIR)/$*.d -c $< -o $@

.PHONY: asm
asm: $(ASMS)

$(ASM_DIR)/%.s: $(SRC_DIR)/%.c | $(ASM_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -fverbose-asm -S $< -o $@

.PHONY: test check-headers test-disorder test-stack test-operation \
        test-checker test-preprocess test-runtime formal-audit \
        formal-model-check
test: check-headers test-disorder test-stack test-operation test-checker \
      test-preprocess test-runtime

check-headers:
	@set -e; for h in $(CHECK_HEADERS); do \
		printf '#include "%s"\n' "$$h" | \
		$(CC) $(CPPFLAGS) -I$(SRC_DIR)/op -I$(TEST_DIR) $(CFLAGS) \
			-x c -fsyntax-only -; \
	done

test-disorder: $(DISORDER_TEST)
	$(DISORDER_TEST)

test-stack: $(STACK_TEST)
	$(STACK_TEST)

test-operation: $(OPERATION_TEST)
	$(OPERATION_TEST)

test-checker: $(CHECKER_TEST)
	CHECKER="$(CHECKER)" sh $(CHECKER_TEST)

test-preprocess: $(PREPROCESS_TEST)
	$(PREPROCESS_TEST)

test-runtime: $(NAME) $(RUNTIME_TEST)
	PUSH_SWAP="$(NAME)" CHECKER="$(CHECKER)" sh $(RUNTIME_TEST)

formal-audit:
	$(srcdir)/formal/audit.sh

formal-model-check:
	python3 $(srcdir)/formal/check_survivor_model.py
	python3 $(srcdir)/formal/check_layered_run_geometry.py

$(DISORDER_TEST): $(DISORDER_TEST_SRCS) $(DISORDER_TEST_HEADERS) $(LIBFT) \
		| $(TEST_BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(DISORDER_TEST_SRCS) $(LIBFT) -o $@

$(STACK_TEST): $(STACK_TEST_SRCS) $(STACK_TEST_HEADERS) | $(TEST_BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(STACK_TEST_SRCS) -o $@

$(OPERATION_TEST): $(OPERATION_TEST_SRCS) $(OPERATION_TEST_HEADERS) \
		| $(TEST_BUILD_DIR)
	$(CC) $(CPPFLAGS) -I$(SRC_DIR)/op $(CFLAGS) \
		$(OPERATION_TEST_SRCS) -o $@

$(PREPROCESS_TEST): $(PREPROCESS_TEST_SRCS) $(PREPROCESS_TEST_HEADERS) \
		$(LIBFT) | $(TEST_BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(PREPROCESS_TEST_SRCS) $(LIBFT) -o $@

.PHONY: install uninstall
install: $(NAME)
	$(INSTALL_DIR) $(DESTDIR)$(BINDIR)
	$(INSTALL_PROGRAM) $(NAME) $(DESTDIR)$(BINDIR)/push_swap

uninstall:
	$(RM) $(DESTDIR)$(BINDIR)/push_swap

.PHONY: mostlyclean clean fclean $(SUB_MCLEAN) $(SUB_CLEAN) $(SUB_FCLEAN)
mostlyclean: $(SUB_MCLEAN)
	$(RM) -r $(BUILD_DIR)

clean: mostlyclean $(SUB_CLEAN)
	$(RM) -r $(LIB_DIR)
	$(RM) $(NAME)

fclean: clean $(SUB_FCLEAN)
	$(RM) $(CONFIG)

$(SUB_MCLEAN): %_mclean:
	$(MAKE) -C $* mostlyclean BUILD_DIR=$(abspath $(LIBFT_BUILD_DIR)) OUT_DIR=$(abspath $(LIB_DIR))
$(SUB_CLEAN): %_clean:
	$(MAKE) -C $* clean BUILD_DIR=$(abspath $(LIBFT_BUILD_DIR)) OUT_DIR=$(abspath $(LIB_DIR))
$(SUB_FCLEAN): %_fclean:
	$(MAKE) -C $* fclean BUILD_DIR=$(abspath $(LIBFT_BUILD_DIR)) OUT_DIR=$(abspath $(LIB_DIR))

.PHONY: re
re:
	$(MAKE) clean
	$(MAKE) all

.SUFFIXES:

-include $(DEPS)
