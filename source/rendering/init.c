/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 18:15:03 by selow             #+#    #+#             */
/*   Updated: 2026/12/03 19:27:57 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

void	init_wall_textures(t_render *r, t_texture *t)
{
	int		i;
	int		width;
	int		height;

	i = -1;
	while (++i < 4)
	{
		r->wall[i].ptr = NULL;
		r->wall[i].addrs = NULL;
		r->wall[i].width = 0;
		r->wall[i].height = 0;
		if (t->wall_textures[i])
		{
			r->wall[i].ptr = mlx_xpm_file_to_image(r->win.mlx,
					t->wall_textures[i], &width, &height);
			if (r->wall[i].ptr)
			{
				r->wall[i].width = width;
				r->wall[i].height = height;
				r->wall[i].addrs = mlx_get_data_addr(r->wall[i].ptr,
						&r->wall[i].bits_per_pixel,
						&r->wall[i].line_len, &r->wall[i].endian);
			}
		}
	}
}

void	init_win_and_img(t_render *r, char *title)
{
	int		screen_width;
	int		screen_height;

	r->win.mlx = mlx_init();
	screen_width = 0;
	screen_height = 0;
	mlx_get_screen_size(r->win.mlx, &screen_width, &screen_height);
	if (screen_width > 0 && screen_height > 0)
	{
		r->width = screen_width;
		r->height = screen_height;
		if (r->width > MAX_RENDER_WIDTH)
			r->width = MAX_RENDER_WIDTH;
		if (r->height > MAX_RENDER_HEIGHT)
			r->height = MAX_RENDER_HEIGHT;
	}
	r->win.mlx_win = mlx_new_window(r->win.mlx, r->width, r->height, title);
	r->img.ptr = mlx_new_image(r->win.mlx, r->width, r->height);
	r->img.addrs = mlx_get_data_addr(r->img.ptr,
			&r->img.bits_per_pixel, &r->img.line_len, &r->img.endian);
}

void	init_renderer_side(t_render *r, t_texture *t, char *title)
{
	r->texture = *t;
	init_win_and_img(r, title);
	init_wall_textures(r, t);
	r->player.x = t->player_x + 0.5;
	r->player.y = t->player_y + 0.5;
	r->player.pitch = 0;
	r->player.mouse_locked = 0;
	r->controls.forward = 0;
	r->controls.backward = 0;
	r->controls.left = 0;
	r->controls.right = 0;
	r->controls.turn_left = 0;
	r->controls.turn_right = 0;
	init_player_dir(r, t);
}
