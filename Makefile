NAME = push_swap
BONUS_NAME = checker
CC = cc
CFLAGS = -Wall -Wextra -Werror -I.
RM = rm -f


SRCS = main.c \
       srcs/operations/push_op.c \
       srcs/operations/rev_rotate_op.c \
       srcs/operations/rotate_op.c \
       srcs/operations/swap_op.c \
       srcs/parsing/ft_split.c \
       srcs/parsing/parse_args_utils.c \
       srcs/parsing/parse_args.c \
       srcs/stack/stack_utils.c \
       srcs/sorting/sorting_medium.c \
       srcs/sorting/sorting_simple.c \
       srcs/sorting/sorting_adaptive.c \
       srcs/sorting/is_sorted.c \
       srcs/bench/bench_utils.c \
       srcs/bench/bench.c \
       srcs/sorting/sorting_complex.c

BONUS_SRCS = bonus/checker.c \
             srcs/operations/push_op.c \
             srcs/operations/rev_rotate_op.c \
             srcs/operations/rotate_op.c \
             srcs/operations/swap_op.c \
             srcs/parsing/ft_split.c \
             srcs/parsing/parse_args_utils.c \
             srcs/parsing/parse_args.c \
             srcs/stack/stack_utils.c \
             srcs/sorting/is_sorted.c \
             bonus/get_next_line.c \
             bonus/get_next_line_utils.c \
             bonus/checker_utils.c

OBJS = $(SRCS:.c=.o)
BONUS_OBJS = $(BONUS_SRCS:.c=.o)

all : $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(BONUS_NAME): $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) -o $(BONUS_NAME)

bonus: all $(BONUS_NAME)


%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS) $(BONUS_OBJS)

fclean: clean
	$(RM) $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re