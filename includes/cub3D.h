/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:00:00 by syee              #+#    #+#             */
/*   Updated: 2026/12/17 00:00:00 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# define MAP_SIZE 102

# include <stdlib.h>

// only .xpm files are allowed, but the size is not decided yet
typedef enum e_texture_enum
{
	NO = 0,
	SO = 1,
	EA = 2,
	WE = 3,
	F = 4,
	C = 5
}	t_texture_enum;

typedef enum e_fulfilled_flag
{
	CHECKING_FILE_TEXTURE = 0,
	MAP_ERROR = 1,
	TEXTURE_ERROR = 2,
	FULFILLED_FILE = 3,
	CHECKING_MAP_CONTENT = 4
}	t_fulfilled_flag;

typedef enum e_map_flag
{
	BEFORE_MAP_CHECKING = 0,
	DURING_MAP_CHECKING = 1,
	AFTER_MAP_CHECKING = 2
}	t_map_flag;

typedef struct s_texture
{
	int		floor[3];
	int		ceiling[3];
	char	*wall_textures[4];
	char	*floor_ceiling[2];
	char	map[MAP_SIZE][MAP_SIZE];
	int		player_x;
	int		player_y;
	char	player_dir;
}	t_texture;

#endif
