/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_helper.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: selow <selow@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 12:40:00 by selow             #+#    #+#             */
/*   Updated: 2026/11/23 12:40:00 by selow            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

static void	if_dir_n_or_s(t_render *r, double plane_length, char direction)
{
	if (direction == 'N')
	{
		r->player.dir_x = 0;
		r->player.dir_y = -1;
		r->player.plane_x = plane_length;
		r->player.plane_y = 0;
	}
	else if (direction == 'S')
	{
		r->player.dir_x = 0;
		r->player.dir_y = 1;
		r->player.plane_x = -plane_length;
		r->player.plane_y = 0;
	}
}

static void	if_dir_w_or_e(t_render *r, double plane_length, char direction)
{
	if (direction == 'W')
	{
		r->player.dir_x = -1;
		r->player.dir_y = 0;
		r->player.plane_x = 0;
		r->player.plane_y = -plane_length;
	}
	else if (direction == 'E')
	{
		r->player.dir_x = 1;
		r->player.dir_y = 0;
		r->player.plane_x = 0;
		r->player.plane_y = plane_length;
	}
}

void	init_player_dir(t_render *r, t_texture *t)
{
	char	direction;
	double	plane_length;

	direction = t->player_dir;
	plane_length = tan(FOV / 2.0);
	if_dir_n_or_s(r, plane_length, direction);
	if_dir_w_or_e(r, plane_length, direction);
}
