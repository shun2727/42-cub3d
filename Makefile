CFLAGS = -g -O3 -Wall -Werror -Wextra
CC = gcc
LIB = -lXext -lX11 -lm -lbsd

INC = -I ./includes -I ./Libft -I ./minilibx-linux -I ./Libft/ft_printf
LIBFT = Libft/libft.a
MINILIBX = minilibx-linux/libmlx.a

SRC = source/main.c \
source/helper_functions/chr_count.c \
source/helper_functions/ft_rstrstr.c \
source/helper_functions/ft_strdup_nl.c \
source/helper_functions/is_blank_line.c \
source/parsing/decision_tree/read_file.c \
source/parsing/decision_tree/mod_flag_fulfilled.c \
source/parsing/path_parsing/parse_map_path.c \
source/parsing/path_parsing/add_player_info.c \
source/parsing/decision_tree/map_path_check.c \
source/parsing/decision_tree/map_texture_check.c \
source/parsing/texture_parsing/parse_map_texture.c \
source/parsing/path_parsing/validate_map_path.c \
source/parsing/path_parsing/map_flood.c \
source/parsing/clean_up/clean_up_and_debug.c \
source/rendering/graphics/colors.c \
source/rendering/graphics/draw.c \
source/rendering/graphics/draw_wall.c \
source/rendering/graphics/fill_background_row.c \
source/rendering/graphics/put_pixel.c \
source/rendering/graphics/render.c \
source/rendering/initialization/init.c \
source/rendering/initialization/init_helper.c \
source/rendering/input/hooks.c \
source/rendering/input/hooks_helper.c \
source/rendering/movement/move.c \
source/rendering/movement/movement.c \
source/rendering/movement/rotate_left_right.c \
source/rendering/raycasting/shoot_rays.c



OBJ_DIR = build
OBJ = $(patsubst source/%.c,$(OBJ_DIR)/%.o,$(SRC))
HEADERS = includes/cub3D.h includes/parsing.h includes/render.h

NAME = cub3D

all : $(NAME)

$(LIBFT):
	@$(MAKE) -C Libft

$(MINILIBX):
	@$(MAKE) -C minilibx-linux

$(NAME): $(OBJ) $(LIBFT) $(MINILIBX)
	$(CC) $(CFLAGS) $^ $(LIB) -o $@

$(OBJ_DIR)/%.o : source/%.c $(HEADERS)
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INC) -c $< -o $@

clean: 
	@rm -rf $(OBJ_DIR)
	@$(MAKE) -C Libft clean
	@$(MAKE) -C minilibx-linux clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C Libft fclean

re: fclean all

.PHONY : all clean fclean re
