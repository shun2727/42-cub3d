/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_flood.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 20:44:05 by syee              #+#    #+#             */
/*   Updated: 2026/12/09 13:26:01 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

/***
 * @brief Used by check_position, if position is inside map , values will
 * either be 0 or ' '
 */
bool	is_inside(int row, int col, char map[MAP_SIZE][MAP_SIZE])
{
	if (map[row][col] == '0' || map[row][col] == ' ')
		return (true);
	return (false);
}

/***
 * @brief Used by check_position, if position touches outside the map
 * values will be either \0 or o 
 */
bool	is_outside(int row, int col, char map[MAP_SIZE][MAP_SIZE])
{
	if (map[row][col] == 'o' || map[row][col] == '\0')
		return (true);
	return (false);
}

 /***
  * @brief Used by flood_inside_map, to check if the inner map is 
  * exposed to the outside starting from the player's position
  */
int	check_position(int row, int col, char (*map)[MAP_SIZE][MAP_SIZE])
{
	if (is_inside(row, col, *map))
	{
		(*map)[row][col] = 'i';
		return (flood_inside_map(row, col, map));
	}
	if (is_outside(row, col, *map))
		return (1);
	return (0);
}
