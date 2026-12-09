/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map_path.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/26 17:32:03 by syee              #+#    #+#             */
/*   Updated: 2026/12/09 13:31:31 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

bool	dup_map(char ori_map[MAP_SIZE][MAP_SIZE],
	char (*map_copy)[MAP_SIZE][MAP_SIZE])
{
	int		row;
	int		col;
	bool	flag;

	row = 0;
	flag = false;
	while (row < MAP_SIZE)
	{
		col = 0;
		while (col < MAP_SIZE)
		{
			if ((ori_map)[row][col] != '\0' && (ori_map)[row][col] != '\n')
				flag = true;
			(*map_copy)[row][col] = ori_map[row][col];
			col++;
		}
		row++;
	}
	return (flag);
}

/**
 * @brief Recursively floods the inside of the map
 * 
 * @param row 
 * @param col 
 * @param map
 * @return 0 on success, 1 on failure
 */
int	flood_inside_map(int row, int col, char (*map)[MAP_SIZE][MAP_SIZE])
{
	if (col + 1 < MAP_SIZE)
	{
		if (check_position(row, col + 1, map) != 0)
			return (1);
	}
	if (col - 1 >= 0)
	{
		if (check_position(row, col - 1, map) != 0)
			return (1);
	}
	if (row + 1 < MAP_SIZE)
	{
		if (check_position(row + 1, col, map) != 0)
			return (1);
	}
	if (row - 1 >= 0)
	{
		if (check_position(row - 1, col, map) != 0)
			return (1);
	}
	return (0);
}

/**
 * @brief explanaiton on the map, fills current visited, 
 * then checks and passes coordinates front, back, down, up
 * 
 * @param row 
 * @param col 
 */
void	flood_outside_map(int row, int col, char (*map)[MAP_SIZE][MAP_SIZE])
{
	if ((*map)[row][col] == '\0')
		(*map)[row][col] = 'o';
	if ((col + 1 < MAP_SIZE) && (*map)[row][col + 1] == '\0')
		flood_outside_map(row, col + 1, map);
	if ((col - 1 >= 0) && (*map)[row][col - 1] == '\0')
		flood_outside_map(row, col - 1, map);
	if ((row + 1 < MAP_SIZE) && (*map)[row + 1][col] == '\0')
		flood_outside_map(row + 1, col, map);
	if ((row - 1 >= 0) && (*map)[row - 1][col] == '\0')
		flood_outside_map(row - 1, col, map);
}
