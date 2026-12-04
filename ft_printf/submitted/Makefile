srcdir = .
SHELL = /usr/bin/env bash

LIBFT_DIR = $(srcdir)/libft
SUB_DIRS = $(LIBFT_DIR)
SUB_MCLEAN = $(addsuffix _mclean, $(SUB_DIRS))
SUB_CLEAN = $(addsuffix _clean, $(SUB_DIRS))
SUB_FCLEAN = $(addsuffix _fclean, $(SUB_DIRS))
SRC_DIR = $(srcdir)/src
SRC_DIR_BONUS = $(srcdir)/bonus/src

SRCS = $(addprefix $(SRC_DIR)/, \
       ft_printf.c \
       ft_printf_io.c \
       ft_printf_fmt.c \
       )
SRCS_BONUS = $(addprefix $(SRC_DIR_BONUS)/, \
             ft_printf_bonus.c \
             )

OUT_DIR = .
LIB_DIR = lib

BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
DEP_DIR = $(BUILD_DIR)/dep
ASM_DIR = $(BUILD_DIR)/asm
TMP_DIR = $(BUILD_DIR)/tmp

BUILD_DIR_BONUS = bonus/build
OBJ_DIR_BONUS = $(BUILD_DIR_BONUS)/obj
DEP_DIR_BONUS = $(BUILD_DIR_BONUS)/dep
ASM_DIR_BONUS = $(BUILD_DIR_BONUS)/asm
TMP_DIR_BONUS = $(BUILD_DIR_BONUS)/tmp

LIBFT = $(LIB_DIR)/libft.a
CONFIG = config.mk

NAME = $(OUT_DIR)/libftprintf.a
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS = $(SRCS:$(SRC_DIR)/%.c=$(DEP_DIR)/%.d)
ASMS = $(SRCS:$(SRC_DIR)/%.c=$(ASM_DIR)/%.s)

OBJS_BONUS = $(SRCS_BONUS:$(SRC_DIR_BONUS)/%.c=$(OBJ_DIR_BONUS)/%.o)
DEPS_BONUS = $(SRCS_BONUS:$(SRC_DIR_BONUS)/%.c=$(DEP_DIR_BONUS)/%.d)
ASMS_BONUS = $(SRCS_BONUS:$(SRC_DIR_BONUS)/%.c=$(ASM_DIR_BONUS)/%.s)

CC = cc
CPPFLAGS = -I$(srcdir)/include -I$(SRC_DIR) -I$(srcdir)/bonus/include -I$(LIBFT_DIR)/include
CFLAGS = -Wall -Wextra -Werror
DEPFLAGS = -MMD -MP

CFLAGS_ALL = $(CPPFLAGS) $(CFLAGS) $(DEPFLAGS)

RM = rm -f

-include $(CONFIG)

UNAME ?= $(shell uname -s)
ifeq ($(UNAME), Linux)
AR ?= ar
ARFLAGS ?= -rcsD
else ifeq ($(UNAME), Darwin)
AR ?= ZERO_AR_DATE=1 ar
ARFLAGS ?= -rcs
endif


.PHONY: all
all: $(NAME)

$(NAME): $(BUILD_DIR)/.M
$(BUILD_DIR)/.M: $(OBJS) $(LIBFT) | $(OUT_DIR)
	$(RM) $(NAME).tmp
	$(RM) -r $(TMP_DIR)
	mkdir -p $(TMP_DIR)
	cd $(TMP_DIR) && $(AR) x $(abspath $(LIBFT))
	$(AR) $(ARFLAGS) $(NAME).tmp $(OBJS) \
		$(addprefix $(TMP_DIR)/, $(shell $(AR) t $(abspath $(LIBFT))))
	$(RM) -r $(TMP_DIR)
	mv -f $(NAME).tmp $(NAME)
	$(RM) $(BUILD_DIR_BONUS)/.B
	touch $@

.PHONY: bonus
bonus: $(BUILD_DIR_BONUS)/.B
$(BUILD_DIR_BONUS)/.B: $(OBJS_BONUS) $(LIBFT) | $(OUT_DIR)
	$(RM) $(NAME).tmp
	$(RM) -r $(TMP_DIR_BONUS)
	mkdir -p $(TMP_DIR_BONUS)
	cd $(TMP_DIR_BONUS) && $(AR) x $(abspath $(LIBFT))
	$(AR) $(ARFLAGS) $(NAME).tmp $(OBJS_BONUS) \
		$(addprefix $(TMP_DIR_BONUS)/, $(shell $(AR) t $(abspath $(LIBFT))))
	$(RM) -r $(TMP_DIR_BONUS)
	mv -f $(NAME).tmp $(NAME)
	$(RM) $(BUILD_DIR)/.M
	touch $@

.PHONY: subdirs $(SUB_DIRS)
subdirs: $(SUB_DIRS)
$(SUB_DIRS):
	$(MAKE) -C $@ BUILD_DIR=$(abspath $(BUILD_DIR)) OUT_DIR=$(abspath $(LIB_DIR))
$(LIBFT): $(LIBFT_DIR)

$(OBJ_DIR) $(OBJ_DIR_BONUS) $(DEP_DIR) $(DEP_DIR_BONUS) $(ASM_DIR) $(ASM_DIR_BONUS) $(OUT_DIR):
	mkdir -p $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR) $(DEP_DIR)
	$(CC) $(CFLAGS_ALL) -MF $(DEP_DIR)/$*.d -c $< -o $@

$(OBJ_DIR_BONUS)/%.o: $(SRC_DIR_BONUS)/%.c | $(OBJ_DIR_BONUS) $(DEP_DIR_BONUS)
	$(CC) $(CFLAGS_ALL) -MF $(DEP_DIR_BONUS)/$*.d -c $< -o $@

.PHONY: asm
asm: $(ASMS)
$(ASM_DIR)/%.s: $(SRC_DIR)/%.c | $(ASM_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -fverbose-asm -S $< -o $@

.PHONY: asm_bonus
asm_bonus: $(ASMS_BONUS)
$(ASM_DIR_BONUS)/%.s: $(SRC_DIR_BONUS)/%.c | $(ASM_DIR_BONUS)
	$(CC) $(CPPFLAGS) $(CFLAGS) -fverbose-asm -S $< -o $@

.PHONY: mostlyclean clean fclean $(SUB_MCLEAN) $(SUB_CLEAN) $(SUB_FCLEAN)
mostlyclean: $(SUB_MCLEAN)
	$(RM) -r $(BUILD_DIR) $(BUILD_DIR_BONUS)
clean: mostlyclean $(SUB_CLEAN)
	$(RM) $(NAME) $(BONUS)
	$(RM) -r $(LIB_DIR)
fclean: clean $(SUB_FCLEAN)
	$(RM) $(CONFIG)
$(SUB_MCLEAN): %_mclean:
	$(MAKE) -C $* mostlyclean BUILD_DIR=$(abspath $(BUILD_DIR)) OUT_DIR=$(abspath $(LIB_DIR))
$(SUB_CLEAN): %_clean:
	$(MAKE) -C $* clean BUILD_DIR=$(abspath $(BUILD_DIR)) OUT_DIR=$(abspath $(LIB_DIR))
$(SUB_FCLEAN): %_fclean:
	$(MAKE) -C $* fclean BUILD_DIR=$(abspath $(BUILD_DIR)) OUT_DIR=$(abspath $(LIB_DIR))

.PHONY: re
re:
	$(MAKE) clean
	$(MAKE) all

.SUFFIXES:
(%) : % ;
%.a : ;

-include $(DEPS)
