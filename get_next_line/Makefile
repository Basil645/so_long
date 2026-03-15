CC = cc
CFLAGS = -Wall -Werror -Wextra
SRCS = get_next_line_utils.c get_next_line.c

OBJS = $(SRCS:.c=.o)
NAME = get_next_line.a

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)
clean:
	rm -f $(OBJS)
fclean: clean
	rm -f $(NAME)
re:	fclean $(NAME)

.PHONY: all clean fclean re
