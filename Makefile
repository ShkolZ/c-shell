NAME = c-shell

GCC = gcc
CFLAGS = -Wextra -Werror -Wall

SRCS = main.c input.c helpers.c builtins.c terminal.c history.c
OBJS = $(SRCS:.c=.o)


run memory: all clean
	valgrind ./$(NAME)

run: all clean 
	./$(NAME)

all: $(NAME)

$(NAME): $(OBJS)
	$(GCC) $(CFLAGS) $(OBJS) -o ${NAME}

%.o: %.c c_shell.h
	$(GCC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all


.PHONY: all re clean fclean
