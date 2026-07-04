# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: asautier <asautier@learner.42.tech>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/05/22 15:10:21 by asautier          #+#    #+#              #
#    Updated: 2026/06/25 18:57:55 by asautier         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME := minishell
CC := cc
CFLAGS := -Wall -Wextra -Werror
SRC := ./src/main.c \
       ./src/utils.c \
       ./src/signals.c \
       ./src/lexer/lexer_init.c \
       ./src/lexer/lexer_utils.c \
       ./src/lexer/token_utils.c \
       ./src/parser/checker.c \
       ./src/parser/parser.c \
       ./src/parser/parser_utils.c \
       ./src/parser/heredoc.c
LFTPATH := ./libft
OBJS := $(SRC:.c=.o)

LIBFT: 
	make -C ./libft all

all: LIBFT $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) -L$(LFTPATH) -lft -lreadline

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)
	make -C $(LFTPATH) clean

fclean: clean
	rm -f $(NAME)

re: fclean
	make all

