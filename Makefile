NAME = push_swap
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
       srcs/parsing/parse_flags.c \
       srcs/stack/stack_utils.c \
       srcs/sorting/sorting_medium.c \
       srcs/sorting/sorting_simple.c \
       srcs/sorting/adaptive_algorithm.c \
       srcs/sorting/is_sorted.c

OBJS = $(SRCS:.c=.o)

all : $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean :
	$(RM) $(OBJS)

fclean : clean
	$(RM) $(NAME)

re : fclean all

.PHONY : clean