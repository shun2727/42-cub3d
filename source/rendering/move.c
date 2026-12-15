/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: selow <selow@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 12:40:00 by selow             #+#    #+#             */
/*   Updated: 2026/11/23 12:40:00 by selow            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

static int	move_by_vector(t_render *r, double dir_x, double dir_y,
		double distance)
{
	double	new_x;
	double	new_y;

	new_x = r->player.x + dir_x * distance;
	new_y = r->player.y + dir_y * distance;
	if (can_move_to(r, new_x, r->player.y))
		r->player.x = new_x;
	if (can_move_to(r, r->player.x, new_y))
		r->player.y = new_y;
	return (0);
}

int	move_forward(t_render *r, double distance)
{
	return (move_by_vector(r, r->player.dir_x, r->player.dir_y, distance));
}

int	move_backward(t_render *r, double distance)
{
	return (move_by_vector(r, -r->player.dir_x, -r->player.dir_y, distance));
}

int	move_left(t_render *r, double distance)
{
	return (move_by_vector(r, -r->player.plane_x, -r->player.plane_y,
			distance));
}

int	move_right(t_render *r, double distance)
{
	return (move_by_vector(r, r->player.plane_x, r->player.plane_y,
			distance));
}
