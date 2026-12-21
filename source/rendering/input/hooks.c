/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 12:40:00 by selow             #+#    #+#             */
/*   Updated: 2026/12/21 20:29:10 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

int	key_release_hook(int keycode, t_render *r)
{
	set_key_state(keycode, r, 0);
	return (0);
}

int	mouse_button_hook(int button, int x, int y, t_render *r)
{
	(void)x;
	(void)y;
	if (button != MOUSE_BUTTON1)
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
	static struct timeval	last_update;
	static int				initialized;
	struct timeval			now;
	double					delta_time;
	double					distance;

	if (gettimeofday(&now, NULL) != 0)
		return (perror("gettimeofday"), 1);
	if (!initialized)
	{
		last_update = now;
		initialized = 1;
		return (0);
	}
	delta_time = now.tv_sec - last_update.tv_sec
		+ (now.tv_usec - last_update.tv_usec) / 1000000.0;
	last_update = now;
	if (delta_time <= 0.0)
		return (0);
	if (delta_time > MAX_FRAME_DELTA)
		delta_time = MAX_FRAME_DELTA;
	distance = MOVE_SPEED * delta_time;
	return (move_player(r, distance, delta_time), 0);
}

int	key_hook(int keycode, t_render *r)
{
	set_key_state(keycode, r, 1);
	if (keycode == KEY_ESC)
	{
		
		close_window(r);
	}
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
