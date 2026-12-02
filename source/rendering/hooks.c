/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: selow <selow@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 12:40:00 by selow             #+#    #+#             */
/*   Updated: 2026/11/23 12:40:00 by selow            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

#include <time.h>

#define MOVE_SPEED 4.8
#define TURN_SPEED 3.144
#define MAX_FRAME_DELTA 0.05

static void	set_key_state(int keycode, t_render *r, int pressed)
{
	if (keycode == XK_w || keycode == XK_W)
		r->controls.forward = pressed;
	if (keycode == XK_s || keycode == XK_S)
		r->controls.backward = pressed;
	if (keycode == XK_a || keycode == XK_A)
		r->controls.left = pressed;
	if (keycode == XK_d || keycode == XK_D)
		r->controls.right = pressed;
	if (keycode == XK_q || keycode == XK_Q)
		r->controls.turn_left = pressed;
	if (keycode == XK_e || keycode == XK_E)
		r->controls.turn_right = pressed;
}

int	close_window(t_render *r)
{
	if (r->win.mlx)
		mlx_loop_end(r->win.mlx);
	return (0);
}

int	key_release_hook(int keycode, t_render *r)
{
	set_key_state(keycode, r, 0);
	return (0);
}

int	mouse_button_hook(int button, int x, int y, t_render *r)
{
	(void)x;
	(void)y;
	if (button != Button1)
		return (0);
	r->player.mouse_locked = !r->player.mouse_locked;
	if (r->player.mouse_locked)
	{
		mlx_mouse_hide(r->win.mlx, r->win.mlx_win);
		mlx_mouse_move(r->win.mlx, r->win.mlx_win,
			r->width / 2, r->height / 2);
	}
	else
		mlx_mouse_show(r->win.mlx, r->win.mlx_win);
	return (0);
}

int	update_held_keys(t_render *r)
{
	static struct timespec	last_update;
	static int				initialized;
	struct timespec			now;
	double					delta_time;
	double					distance;
	double					turn;

	if (clock_gettime(CLOCK_MONOTONIC, &now) != 0)
		return (perror("clock_gettime"), 1);
	if (!initialized)
	{
		last_update = now;
		initialized = 1;
		return (0);
	}
	delta_time = now.tv_sec - last_update.tv_sec
		+ (now.tv_nsec - last_update.tv_nsec) / 1000000000.0;
	last_update = now;
	if (delta_time <= 0.0)
		return (0);
	if (delta_time > MAX_FRAME_DELTA)
		delta_time = MAX_FRAME_DELTA;
	distance = MOVE_SPEED * delta_time;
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
	return (0);
}

int	key_hook(int keycode, t_render *r)
{
	set_key_state(keycode, r, 1);
	if (keycode == ESC_KEY)
		close_window(r);
	if (keycode == 0xff51) // mouse
		rotate_by(r, -0.1);
	if (keycode == 0xff53) // mouse 
		rotate_by(r, 0.1);
	if (keycode == XK_Up)
		adjust_pitch(r, 20);
	if (keycode == XK_Down)
		adjust_pitch(r, -20);
	return (0);
}

int	mouse_hook(int x, int y, t_render *r)
{
	int	delta_x;
	int	center_x;
	int	center_y;

	if (!r->player.mouse_locked)
		return (0);
	center_x = r->width / 2;
	center_y = r->height / 2;
	delta_x = x - center_x;
	if (delta_x)
		rotate_by(r, delta_x * 0.001);
	if (x != center_x || y != center_y)
		mlx_mouse_move(r->win.mlx, r->win.mlx_win, center_x, center_y);
	return (0);
}
