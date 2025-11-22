CC		:= clang

SRC		:= src/main.c				\
		   src/flags.c				\
		   src/logger.c				\
		   src/grammar.c			\
		   src/grammar/toks.c		\
		   src/grammar/value.c		\
		   src/grammar/print.c		\
		   src/dict/update.c		\
		   src/linked_list/update.c	\
		   src/token.c

OBJ		:= $(SRC:.c=.o)
CFLAGS	:= -Wall -Wextra -Wall -O3 -Iinc

ifeq ($(DEBUG), 1)
	CFLAGS	+= -g3 
endif

NAME	:= holyc

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: all clean fclean re
