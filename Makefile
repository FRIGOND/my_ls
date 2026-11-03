##
## EPITECH PROJECT, 2026
## my_ls
## File description:
## Makefile
##

NAME	=	my_ls

SRC	=	basic_function.c	\
		chained_list_print.c	\
		chained_list_recursion.c	\
		my_ls.c	\
		my_put_nbr.c	\
		opendir.c	\
		display/display_classic.c	\
		display/display_lflag.c	\
		display/sort_displaylist_for_tflag.c	\
		display/what_display.c

OBJ	=	$(SRC:.c=.o)

CFLAGS	=	-Wall -Wextra -g -I.

all:	$(NAME)

$(NAME):	$(OBJ)
	$(CC) -o $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)

re:	fclean all

.PHONY:	all clean fclean re
