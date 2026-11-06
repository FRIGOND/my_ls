##
## EPITECH PROJECT, 2026
## my_ls
## File description:
## Makefile
##

NAME	=	my_ls

SRC	=	my_ls.c	\
		open.c	\
		basic_function/basic_function1.c	\
		basic_function/basic_function2.c	\
		chained_list/chained_list_print.c	\
		chained_list/chained_list_recursion.c	\
		display/display_classic.c	\
		display/display_lflag.c	\
		display/sort_displaylist_for_tflag.c	\
		display/what_display.c	\
		display/sort_alphabetical.c

OBJ	=	$(SRC:.c=.o)

CFLAGS	=	-I.

all:	$(NAME)

$(NAME):	$(OBJ)
	$(CC) -o $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)

re:	fclean all

.PHONY:	all clean fclean re
