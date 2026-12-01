
NAME = testing
NAME_FLAGS = -Wall -Wextra -Werror -I../../includes -Imlx_linux -Ilibft mlx_linux/libmlx_Linux.a -Lmlx_linux -lmlx_Linux -L/usr/lib -lXext -lX11 -lm -lz
OBJ_FLAGS = -Wall -Wextra -Werror -I/usr/include -Imlx_linux -O3 -I../../includes -Ilibft
CC = cc
RM = rm -f

LIB_PATH = ./libft
LIBFT = $(LIB_PATH)/libft.a

SRC =	test.c \
	init.c \
	put_pixel.c \
	render.c \
	shoot_rays.c \
	hooks.c \
	movement.c \
	draw.c \
	colors.c

OBJS = $(SRC:%.c=%.o)
TEST_NAME = renderer_tests
TEST_SRC = renderer_tests.c
TEST_COMPONENTS = shoot_rays.c movement.c colors.c put_pixel.c draw.c

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(OBJS) $(LIBFT) $(NAME_FLAGS) -o $(NAME)

test: $(TEST_NAME)
	./$(TEST_NAME)

$(TEST_NAME): $(TEST_SRC) $(TEST_COMPONENTS)
	$(CC) $(OBJ_FLAGS) $(TEST_SRC) $(TEST_COMPONENTS) $(LIB_PATH)/libft.a -I/usr/include -I../../Libft -I../../includes -L/usr/lib -lXext -lX11 -lm -lz -o $(TEST_NAME)

$(LIBFT):
	$(MAKE) -C $(LIB_PATH)

%.o: %.c $(INCS)
	$(CC) $(OBJ_FLAGS) -c $< -o $@

bonus: $(BONUSES:.c=.o)
	$(AR) $(NAME) $^

clean:
	$(RM) $(OBJS)
	$(RM) $(TEST_NAME)
	$(MAKE) -C $(LIB_PATH) clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIB_PATH) fclean

re: fclean all

.PHONY: re fclean bonus all clean


