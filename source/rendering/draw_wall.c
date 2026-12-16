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

void	flip_texture_x(t_render *r, t_img *texture, int *texture_x)
{
	if ((r->ray.wall_hit == 'x' && r->ray.dir_x < 0)
		|| (r->ray.wall_hit == 'y' && r->ray.dir_y > 0))
		*texture_x = texture->width - *texture_x - 1;
}

void	init_wall_col(t_wall_col *c, t_render *r, t_img *texture)
{
	c->r = r;
	c->texture = texture;
	c->texture_x = (int)(r->ray.wall_x * texture->width);
	flip_texture_x(r, texture, &c->texture_x);
	c->texture_step = (double)texture->height / r->ray.projected_height;
	c->texture_pos = (c->y - r->ray.projected_start) * c->texture_step;
	c->texture_fast = (texture->addrs && texture->width > 0
			&& texture->height > 0 && c->texture_x >= 0
			&& c->texture_x < texture->width
			&& texture->bits_per_pixel == 32 && !texture->endian);
}

void	draw_wall_pixel_fast(t_wall_col *c, int texture_y)
{
	unsigned int	pixel;

	pixel = *(unsigned int *)(c->texture->addrs
			+ texture_y * c->texture->line_len + c->texture_x * 4);
	pixel &= 0x00ffffff;
	put_pixel(c->r, c->x, c->y, (int)pixel);
}

void	draw_wall_pixel(t_wall_col *c)
{
	int	texture_y;

	texture_y = (int)c->texture_pos;
	if (texture_y >= c->texture->height)
		texture_y = c->texture->height - 1;
	if (c->texture_fast && texture_y >= 0)
		draw_wall_pixel_fast(c, texture_y);
	else
		put_pixel(c->r, c->x, c->y,
			texture_pixel(c->texture, c->texture_x, texture_y));
	c->texture_pos += c->texture_step;
}
