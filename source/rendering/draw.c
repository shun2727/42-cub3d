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

static void	fill_background_row(t_render *r, int y, int color)
{
	char	*row;
	int		x;
	int		i;

	if (r->img.bits_per_pixel != 32)
	{
		x = 0;
		while (x < r->width)
		{
			put_pixel(r, x, y, color);
			x++;
		}
		return ;
	}
	row = r->img.addrs + y * r->img.line_len;
	x = 0;
	while (x < r->width)
	{
		i = x * 4;
		if (r->img.endian)
		{
			row[i] = color >> 16;
			row[i + 1] = color >> 8;
			row[i + 2] = color;
		}
		else
		{
			row[i] = color;
			row[i + 1] = color >> 8;
			row[i + 2] = color >> 16;
		}
		row[i + 3] = 0;
		x++;
	}
}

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

void	draw_wall_column(t_render *r, int x)
{
	int	y;
	int	texture_x;
	int	texture_y;
	int	line_height;
	int	fallback_color;
	int	has_texture;
	double	texture_step;
	double	texture_pos;
	t_img	*texture;

	y = r->ray.draw_start;
	texture = &r->wall[r->ray.wall_texture];
	line_height = r->ray.projected_height;
	has_texture = (texture->ptr != NULL);
	fallback_color = 0;
	if (!has_texture)
		fallback_color = wall_color(r);
	else
	{
		texture_x = (int)(r->ray.wall_x * texture->width);
		if ((r->ray.wall_hit == 'x' && r->ray.dir_x < 0)
			|| (r->ray.wall_hit == 'y' && r->ray.dir_y > 0))
			texture_x = texture->width - texture_x - 1;
		texture_step = (double)texture->height / line_height;
		texture_pos = (y - r->ray.projected_start) * texture_step;
	}
	while (y <= r->ray.draw_end)
	{
		if (has_texture)
		{
			texture_y = (int)texture_pos;
			if (texture_y >= texture->height)
				texture_y = texture->height - 1;
			put_pixel(r, x, y, texture_pixel(texture,
					texture_x, texture_y));
			texture_pos += texture_step;
		}
		else
			put_pixel(r, x, y, fallback_color);
		y++;
	}
}
