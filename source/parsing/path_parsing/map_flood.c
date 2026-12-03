/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_flood.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 20:44:05 by syee              #+#    #+#             */
/*   Updated: 2026/11/29 20:49:59 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

bool	is_inside(int row, int col, char map[MAP_SIZE][MAP_SIZE])
{
	if (map[row][col] == '0' || map[row][col] == ' ')
		return (true);
	return (false);
}

bool	is_outside(int row, int col, char map[MAP_SIZE][MAP_SIZE])
{
	if (map[row][col] == 'o' || map[row][col] == '\0')
		return (true);
	return (false);
}

int	check_position(int row, int col, char (*map)[MAP_SIZE][MAP_SIZE])
{
	if (is_inside(row, col + 1, *map))
	{
		(*map)[row][col + 1] = 'i';
		return (flood_inside_map(row, col + 1, map));
	}
	if (is_outside(row, col + 1, *map))
		return (1);
	return (0);
}
