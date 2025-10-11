NAME = ircserv
SRC = $(shell find src -name "*.cpp")
OBJ = $(SRC:.cpp=.o)

CC = c++
DEV_FLAGS = -Wall -Wextra -std=c++98 -g -Iincludes
PORT = 8080
PASS = pass
FLAGS = $(DEV_FLAGS) -Werror -g
LINKS =

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(DEV_FLAGS) $(OBJ) $(LINKS) -o $(NAME)
	make clean

.cpp.o: $(SRC)
	$(CC) $(DEV_FLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

exec: $(ALL)
	./$(NAME) $(PORT) $(PASS)

re: fclean all
