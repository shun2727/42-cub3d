/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_helper.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 12:40:00 by selow             #+#    #+#             */
/*   Updated: 2026/12/22 12:29:32 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

int	close_window(t_render *r)
{
	if (r->win.mlx)
		mlx_loop_end(r->win.mlx);
	printf("Exiting cub3D...\n");
	return (0);
}

void	set_key_state(int keycode, t_render *r, int pressed)
{
	if (keycode == KEY_W)
		r->controls.forward = pressed;
	if (keycode == KEY_S)
		r->controls.backward = pressed;
	if (keycode == KEY_A)
		r->controls.left = pressed;
	if (keycode == KEY_D)
		r->controls.right = pressed;
	if (keycode == KEY_Q || keycode == KEY_LEFT)
		r->controls.turn_left = pressed;
	if (keycode == KEY_E || keycode == KEY_RIGHT)
		r->controls.turn_right = pressed;
}

void	move_player(t_render *r, double distance, double delta_time)
{
	double					turn;

	turn = TURN_SPEED * delta_time;
	if (r->controls.forward)
		move_forward(r, distance);
	if (r->controls.backward)
		move_backward(r, distance);
	if (r->controls.left)
		move_left(r, distance);
	if (r->controls.right)
		move_right(r, distance);
	if (r->controls.turn_left)
		rotate_by(r, -turn);
	if (r->controls.turn_right)
		rotate_by(r, turn);
}
