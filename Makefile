# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/18 11:37:48 by nashena           #+#    #+#              #
#    Updated: 2025/08/19 13:26:20 by nashena          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo


LIBUTILS_DIR = library
LIBUTILS = $(LIBUTILS_DIR)/libutils.a

SRCS = philo.c \
		utils.c \
		initialization.c \
		monitoring.c \
		lifecycle.c 

OBJS = $(SRCS:.c=.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -I$(LIBUTILS_DIR)

all:$(LIBUTILS) $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBUTILS) -o $(NAME)

%.o: %.c philo.h
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBUTILS):
	$(MAKE) -C $(LIBUTILS_DIR)

clean:
	rm -f $(OBJS)
	$(MAKE) -C $(LIBUTILS_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBUTILS_DIR) fclean

re: fclean all

.PHONY: all clean fclean re