CC		:= clang

DEBUG_SRC_MAIN	:= src/debug/main.c
DEBUG_SRC		:= src/debug/commands.c				\
				src/debug/context/create.c			\
				src/debug/context/free.c			\
				src/debug/context/free_grammar.c	\
				src/debug/context/free_token.c		\
				src/debug/context/free_lists.c		\
				src/debug/completion.c				\
				src/debug/history.c					\
				src/debug/ui.c
SRC_MAIN		:= src/main.c
SRC				:= src/flags.c				\
				src/logger.c				\
				src/grammar.c				\
				src/grammar/toks.c			\
				src/grammar/value.c			\
				src/grammar/print.c			\
				src/dict/update.c			\
				src/linked_list/update.c	\
				src/token.c

OBJ			:= $(SRC:.c=.o) $(SRC_MAIN:.c=.o)
DEBUG_OBJ	:= $(SRC:.c=.o) $(DEBUG_SRC:.c=.o) $(DEBUG_SRC_MAIN:.c=.o)
CFLAGS		:= -Wall -Wextra -Wall -O3 -Iinc -g3
LDFLAGS		:= -lreadline

ifeq ($(DEBUG), 1)
	CFLAGS	+= -g3 
endif

NAME		:= holyc
DEBUG_NAME	:= holyc_debug

all: $(NAME) $(DEBUG_NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

$(DEBUG_NAME): $(DEBUG_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: all clean fclean re
