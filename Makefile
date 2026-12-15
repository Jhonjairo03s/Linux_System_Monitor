NAME        = sysmon

CC          = cc
CFLAGS      = -Wall -Wextra -Werror -pthread -g3 -O0 -std=c99

LDFLAGS     = -L/home/jhonjairo03s/Escritorio/Otros/C/
LDLIBS      = -lfterror

VALGRIND    = valgrind
VGFLAGS     = --leak-check=full \
	      --show-leak-kinds=all \
	      --track-origins=yes \
	      --track-fds=yes \
	      --error-exitcode=1 \
	      -s

ARGS ?=

SRCS        = main.c \
	      init/struct_system.c \
	      src/free_system.c \
	      src/system_info.c \
	      src/write_system.c \
	      libft/ft_strlen.c \
	      libft/ft_strcmp.c \
	      libft/ft_strdup.c \
	      libft/ft_strstr.c \
	      libft/ft_strncmp.c \
	      libft/ft_putnbr.c \
	      libft/ft_memcpy.c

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

valgrind: $(NAME)
	$(VALGRIND) $(VGFLAGS) ./$(NAME) $(ARGS)

.PHONY: all clean fclean re valgrind
