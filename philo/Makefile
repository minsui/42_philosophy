NAME		= philo

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread
INCLUDES	= -I.

SRC_DIR		= src
OBJ_DIR		= obj

SRC			= main.c parse.c utils.c utils_time.c init.c actions.c \
			  print.c sync.c routine.c threads.c monitor.c cleanup.c

OBJ			= $(addprefix $(OBJ_DIR)/, $(SRC:.c=.o))

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c philo.h | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re