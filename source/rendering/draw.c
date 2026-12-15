/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: selow <selow@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 12:40:00 by selow             #+#    #+#             */
/*   Updated: 2026/11/23 12:40:00 by selow            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

void	render_background(t_render *r)
{
	int	y;
	int	horizon;
	int	ceiling_color;
	int	floor_color;
	int	row_color;

	ceiling_color = rgb_to_int(r->texture.ceiling);
	floor_color = rgb_to_int(r->texture.floor);
	horizon = r->height / 2 + (int)r->player.pitch;
	y = 0;
	while (y < r->height)
	{
		row_color = ceiling_color;
		if (y >= horizon)
			row_color = floor_color;
		fill_background_row(r, y, row_color);
		y++;
	}
}

static void	draw_wall_textured(t_render *r, int x, int y, t_img *texture)
{
	t_wall_col	c;

	c.x = x;
	c.y = y;
	init_wall_col(&c, r, texture);
	while (c.y <= r->ray.draw_end)
	{
		draw_wall_pixel(&c);
		c.y++;
	}
}

void	draw_wall_column(t_render *r, int x)
{
	int		y;
	int		fallback_color;
	t_img	*texture;

	y = r->ray.draw_start;
	texture = &r->wall[r->ray.wall_texture];
	if (texture->ptr)
	{
		draw_wall_textured(r, x, y, texture);
		return ;
	}
	fallback_color = wall_color(r);
	while (y <= r->ray.draw_end)
	{
		put_pixel(r, x, y, fallback_color);
		y++;
	}
}
