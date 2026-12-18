/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 19:43:20 by syee              #+#    #+#             */
/*   Updated: 2026/12/17 00:00:00 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "cub3D.h"
# include "libft.h"
# include "ft_printf.h"
# include "get_next_line.h"
# include <stdbool.h>
# include <stdio.h>
# include <fcntl.h>

// helper_functions
int		chr_count(char needle, char *haystack);
char	*ft_rstrstr(char *needle, char *haystack, int needlen);
char	*ft_strdup_nl(const char *src);
bool	is_blank_line(char *str);

// decision tree
int		read_file(char *file, t_texture *texture);
int		flag_check(int *flag, t_texture *texture);
void	read_file_map(int *flag, char *str, t_texture *texture);
void	is_not_blank(t_map_flag *map_flag, int *flag, char *str,
			t_texture *texture);
void	read_file_txt(int *flag, char *str, t_texture *texture, int *txt_cnt);
void	found_non_texture(char *str, int *flag);
void	mod_flag_fulfilled(int *flag, char *str,
			t_fulfilled_flag fulfil_enum);
void	read_file_texture(int *flag, char *str, t_texture *texture,
			int *texture_count);

// texture_parsing
int		feed_texture(char *str, t_texture *texture,
			char **texture_compare);
int		vald_txt(t_texture *texture);
int		extract_int(char *str, char *start, char *end);
int		assign_rgb_value(int arr[3], char *str);
void	init_txt_compare(char **texture_compare);

// path_parsing
void	init_map_texture(char map_texture[8]);
int		check_map_texture(char *str);
int		feed_map(char (*map)[MAP_SIZE][MAP_SIZE], char *str,
			t_texture *texture);
int		validate_map(char (*ori_map)[MAP_SIZE][MAP_SIZE], t_texture *texture);
int		match_direction(char dir);
void	add_player_info(int x, int y, char pos, t_texture *texture);
int		check_position(int row, int col, char (*map)[MAP_SIZE][MAP_SIZE]);

// validate_map_path.c
bool	dup_map(char ori_map[MAP_SIZE][MAP_SIZE],
			char (*map_copy)[MAP_SIZE][MAP_SIZE]);
void	flood_outside_map(int row, int col, char (*map)[MAP_SIZE][MAP_SIZE]);
int		flood_inside_map(int row, int col, char (*map)[MAP_SIZE][MAP_SIZE]);
bool	is_inside(int row, int col, char map[MAP_SIZE][MAP_SIZE]);
bool	is_outside(int row, int col, char map[MAP_SIZE][MAP_SIZE]);

// debugger
void	print_map_debug(char map[MAP_SIZE][MAP_SIZE]);
void	print_struct_debug(t_texture *texture);

// clean up
void	free_texture(t_texture *texture);

#endif
