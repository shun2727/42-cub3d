/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_player_info.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 20:24:11 by syee              #+#    #+#             */
/*   Updated: 2026/11/29 20:48:53 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	add_player_info(int x, int y, char pos, t_texture *texture)
{
	texture->player_x = x + 1;
	texture->player_y = y + 1;
	texture->player_dir = pos;
}
