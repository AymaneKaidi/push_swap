NAME		= push_swap
BONUS_NAME	= checker

SHARED_SRCS	= parse.c parse_flags.c index.c disorder.c \
			  ops_swap.c ops_push.c ops_rotate.c ops_rev_rotate.c \
			  sort_simple.c sort_medium.c sort_complex.c \
			  bench.c utils.c

SRCS		= main.c $(SHARED_SRCS)
BONUS_SRCS	= checker_bonus.c checker_utils_bonus.c $(SHARED_SRCS)

OBJS		= $(SRCS:.c=.o)
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

HEADER		= push_swap.h
CC			= cc
CFLAGS		= -Wall -Wextra -Werror
LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a
LIBFT_H		= $(LIBFT_DIR)/libft.h

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(LIBFT) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(LIBFT) -o $(BONUS_NAME)

%.o: %.c $(HEADER) $(LIBFT_H)
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -f $(OBJS) $(BONUS_OBJS)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re