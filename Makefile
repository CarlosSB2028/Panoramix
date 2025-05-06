##
## EPITECH PROJECT, 2025
## panoramix
## File description:
## Makefile
##

.PHONY: all clean fclean re cs

SRC	=	src/druid.c \
		src/villager.c \

OBJ	=	$(SRC:.c=.o)

CC	=	gcc

CFLAGS	=	-g -W -Wall -Wextra -Werror -I./include -lpthread

NAME	= panoramix

all:	$(NAME)

$(NAME):	$(OBJ)
	$(CC) main.c -o $(NAME) $(OBJ) $(CFLAGS)

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)

cs: fclean
	coding-style . .
	cat coding-style-reports.log
	rm -f coding-style-reports.log

re:	fclean all
