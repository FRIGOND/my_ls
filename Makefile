##
## EPITECH PROJECT, 2026
## my_ls
## File description:
## Makefile
##

NAME	=	my_ls

SRC	=	$(wildcard *.c)	\
		$(wildcard display/*.c)

OBJ	=	$(SRC:.c=.o)

CFLAGS	=	-Wall -Wextra -g -I.

all:	$(NAME)

$(NAME):	$(OBJ)
	epiclang -o $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)

re:	fclean all

.PHONY:	all clean fclean re
