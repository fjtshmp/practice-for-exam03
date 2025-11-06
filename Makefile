# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/03 15:22:00 by shfujita          #+#    #+#              #
#    Updated: 2025/11/06 16:47:47 by shfujita         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC       := cc
CFLAGS   := -Wall -Wextra -Werror -I includes
LDFLAGS  := -pthread

NAME    := philo
SRCDIR  := src
OBJDIR  := obj

SRCS := \
	$(SRCDIR)/main.c \
	$(SRCDIR)/parse.c \
	$(SRCDIR)/init.c \
	$(SRCDIR)/time.c \
	$(SRCDIR)/log.c \
	$(SRCDIR)/philo.c \
	$(SRCDIR)/action.c \
	$(SRCDIR)/monitor.c \
	$(SRCDIR)/simulation.c \
	$(SRCDIR)/cleanup.c

OBJS := $(SRCS:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
DEPS := $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJDIR) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $@

$(OBJDIR):
	@mkdir -p $(OBJDIR)

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	@$(RM) -r $(OBJDIR)

fclean: clean
	@$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
