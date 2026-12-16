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

static void	fill_background_slow(t_render *r, int y, int color)
{
	int	x;

	x = 0;
	while (x < r->width)
	{
		put_pixel(r, x, y, color);
		x++;
	}
}

static void	fill_background_fast(t_render *r, int color,
	unsigned int *pixels)
{
	int	x;

	x = 0;
	while (x < r->width)
	{
		pixels[x] = (unsigned int)color;
		x++;
	}
}

static void	fill_background_bytes(char *row, int width, int color)
{
	int	x;
	int	i;

	x = 0;
	while (x < width)
	{
		i = x * 4;
		row[i] = color >> 16;
		row[i + 1] = color >> 8;
		row[i + 2] = color;
		row[i + 3] = 0;
		x++;
	}
}

void	fill_background_row(t_render *r, int y, int color)
{
	char	*row;

	if (r->img.bits_per_pixel != 32)
	{
		fill_background_slow(r, y, color);
		return ;
	}
	row = r->img.addrs + y * r->img.line_len;
	if (!r->img.endian)
		fill_background_fast(r, color, (unsigned int *)row);
	else
		fill_background_bytes(row, r->width, color);
}
