/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/06 19:00:13 by syee              #+#    #+#             */
/*   Updated: 2026/12/09 13:32:11 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include "render.h"

int main(int argc, char **argv)
{
	t_texture	texture;
	
	texture = (t_texture){0};
	
	if (argc != 2)
		return (ft_printf("Error : Too many arguments\n"), 1);
	if (chr_count('.', "argv[1]") > 0 || !(ft_rstrstr(".cub", argv[1], 4)))
		return (ft_printf("Error : Invalid file type\n"), 1);
	if (read_file(argv[1], &texture) == -1)
		return (1);

	/*
		SELENE'S TESTS
	*/
	// t_texture data1 = {
	// 	.floor = {50, 50, 50},
	// 	.ceiling = {100, 100, 150},

	// 	.wall_textures = {
	// 		"./tests/N.xpm",
	// 		"./tests/S.xpm",
	// 		"./tests/E.xpm",
	// 		"./tests/W.xpm"
	// 	},

	// 	.map = {
	// 		"111111",
	// 		"100001",
	// 		"100N01",
	// 		"100001",
	// 		"111111"    
	// 	},

	// 	.player_x = 3,
	// 	.player_y = 2
	// };

	// t_texture data2 = {
	// 	.floor = {50, 50, 50},
	// 	.ceiling = {100, 100, 150},

	// 	.wall_textures = {
	// 		"./tests/N.xpm",
	// 		"./tests/S.xpm",
	// 		"./tests/E.xpm",
	// 		"./tests/W.xpm"
	// 	},

	// 	.map = {
	// 		"111111",
	// 		"100001",
	// 		"100E01",
	// 		"100001",
	// 		"111111"    
	// 	},

	// 	.player_x = 3,
	// 	.player_y = 2
	// };
	
	
	render(&texture);
	free_texture(&texture);
	return (0);
}