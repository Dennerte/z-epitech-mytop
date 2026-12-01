##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## .
##

CFLAGS  = -Wall -Wextra -Werror -I include
LDFLAGS = -lncurses

SRC = \
	main.c \
	ncurses/ncurses_init.c \
	ncurses/ncurses_draw_top.c \
	ncurses/ncurses_draw_bottom.c \
	system/loadavg.c \
	system/uptime.c \
	system/memory.c \
	system/cpu.c \
	system/user_count.c \
	system/time.c \
	system/tasks.c \
	process/process_parse.c \
	process/process_display.c \
	process/process_input.c \
	process/process_uid.c \
	process/process_sort.c \
	process/process_calc.c

OBJ = $(SRC:.c=.o)

NAME = my_top

all:	$(NAME)

$(NAME):
	clang $(CFLAGS) -o $(NAME) $(SRC) \
	-I../include/ -L../lib/my -lmy -lcrypt $(LDFLAGS)
	mv -f $(NAME) ../

debug:
	epiclang $(CFLAGS) -o $(NAME) $(SRC) \
	-I../include/ -L../lib/my -lmy -lcrypt $(LDFLAGS) -g3
	mv $(NAME) ../

fclean:
	find -name '*~' -delete -o -name '#*#' -delete
	rm -f *.o
	cd ncurses/ && 	rm -f *.o
	cd process/ && 	rm -f *.o
	cd system/ && 	rm -f *.o
	cd ../ && rm -f $(NAME)

clean:
	find -name '*~' -delete -o -name '#*#' -delete

re: fclean all
