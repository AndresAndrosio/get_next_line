NAME = get_next_line_main

CC = cc
CFLAGS = -g -Wall -Wextra -Werror -D BUFFER_SIZE=1
AR = ar rcs
RM = rm -f

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME):  $(OBJS) 
	$(CC) $(OBJS) -o $(NAME) 

%.o: %.c $(LIBFT_H)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re run