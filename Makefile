NAME        = sysmon

CC          = cc
CFLAGS      = -Wall -Wextra -Werror -pthread -std=C99

LDFLAGS     = -L/home/jhonjairo03s/Escritorio/Otros/C/
LDLIBS      = -lfterror

SRCS        = main.c

OBJS        = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LDFLAGS) $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
