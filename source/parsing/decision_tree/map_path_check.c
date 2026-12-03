/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_path_check.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/22 20:28:19 by syee              #+#    #+#             */
/*   Updated: 2026/12/01 16:58:05 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	read_file_map(int *flag, char *str, t_texture *texture)
{
	static t_map_flag	map_flag;

	if (is_blank_line(str))
	{
		if (map_flag == DURING_MAP_CHECKING)
			map_flag = AFTER_MAP_CHECKING;
	}
	else
		is_not_blank(&map_flag, flag, str, texture);
}

void	is_not_blank(t_map_flag *map_flag, int *flag,
	char *str, t_texture *texture)
{
	if (*map_flag == AFTER_MAP_CHECKING)
	{
		ft_printf("Error : lines after map detected\n");
		*flag = MAP_ERROR;
	}
	else
	{
		*map_flag = DURING_MAP_CHECKING;
		if (check_map_texture(str) != 0)
		{
			ft_printf("Error : invalid values found in map :%s\n", str);
			*flag = MAP_ERROR;
		}
		else if (feed_map(&texture->map, str, texture) != 0)
			*flag = MAP_ERROR;
		else if ((*str == '\0') || !ft_strchr(str, '\n'))
		{
			if (validate_map(&texture->map, texture) == 0)
				*flag = FULFILLED_FILE;
			else
				*flag = MAP_ERROR;
		}
	}
}
