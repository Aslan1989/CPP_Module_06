# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: aisaev <aisaev@student.42heilbronn.de>     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/04/05 15:43:27 by aisaev            #+#    #+#              #
#    Updated: 2026/04/05 16:03:42 by aisaev           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

name = identify

SRCS = main.cpp Base.cpp Functions.cpp

OBJS = $(SRCS:.cpp=.o)
CC = c++
CFLAGS = -Wall -Wextra -Werror -std=c++11
RM = rm -f

all: $(name)

$(name): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@
	
clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(name)

re: fclean all

.PHONY: all clean fclean re