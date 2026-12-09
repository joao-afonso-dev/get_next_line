# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: joaooli2 <joaooli2@student.42porto.com>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/03 15:51:45 by joaooli2          #+#    #+#              #
#    Updated: 2026/12/09 15:00:01 by joaooli2         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = get_next_line.a

SCRS = get_next_line.c \
		get_next_line_utils.c

BONUS_SRCS = get_next_line_bonus.c \
				get_next_line_utils_bonus.c

OBJS = $(SCRS:.c=.o)
BONUS_OBJS = $(BONUS_SRCS:.c=.o)

.c.o:
	$(CC) $(CFLAGS) -c $< -o $(<:.c=.o)

CC = cc
RM = rm -f
CFLAGS= -Wextra -Wall -Werror

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

all: $(NAME)

clean:
	$(RM) $(OBJS) $(BONUS_OBJS)

fclean: clean
	$(RM) $(NAME)

bonus: $(BONUS_OBJS)
	ar rcs $(NAME) $(BONUS_OBJS)

re: fclean all

test: all
	$(CC) $(CFLAGS) main.c $(NAME)

leaks:
	$(CC) -g $(CFLAGS) main.c $(NAME)
	valgrind --leak-check=full --show-leak-kinds=all ./a.out

.PHONY: all clean fclean bonus re test leaks
