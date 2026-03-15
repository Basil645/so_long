CC = cc
CFLAGS = -Wall -Werror -Wextra
SRCS = handle_events.c initialize_game.c map_validation1.c \
		map_validation2.c reading_input.c main.c

OBJS = $(SRCS:.c=.o)
NAME = so_long
LIBFT = libft/libft.a
GET_NEXT_LINE = get_next_line/get_next_line.a

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(GET_NEXT_LINE)
	ar rcs $(NAME) $(OBJS)
	cc $(CFLAGS) $(SRCS) -o $(NAME) mlx/libmlx_Linux.a -lXext -lX11 $(GET_NEXT_LINE) $(LIBFT)

$(LIBFT):
	make -C libft
$(GET_NEXT_LINE):
	make -C get_next_line

clean:
	rm -f $(OBJS)
	make -C libft clean
	make -C get_next_line clean
fclean: clean
	rm -f $(NAME)
	make -C libft fclean
	make -C get_next_line fclean
re:	fclean $(NAME)

.PHONY: all clean fclean re
