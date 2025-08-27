CC = gcc
CFLAGS = -Wall -Wextra -Werror -I. -g

NAME = my_mouse

SRCS =	main.c \
		my_mouse.c \
		helpers.c \
		utils_queue.c \
		utils_maze.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

%.o: %.c my_mouse.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
