#include "render.h"

#include <stdio.h>
#include <string.h>

#define TEST_PASS "\033[32mPASS\033[0m"
#define TEST_FAIL "\033[31mFAIL\033[0m"

static int	g_failures;

static void	check(int condition, const char *name)
{
	if (condition)
		printf("[%s] %s\n", TEST_PASS, name);
	else
	{
		printf("[%s] %s\n", TEST_FAIL, name);
		g_failures++;
	}
}

static void	reset_render(t_render *r)
{
	memset(r, 0, sizeof(*r));
	r->width = WIN_WIDTH;
	r->height = WIN_HEIGHT;
	r->texture.ceiling[0] = 100;
	r->texture.ceiling[1] = 100;
	r->texture.ceiling[2] = 150;
	r->texture.floor[0] = 50;
	r->texture.floor[1] = 50;
	r->texture.floor[2] = 50;
}

static void	test_colors(void)
{
	t_render	r;
	t_img		texture;

	reset_render(&r);
	memset(&texture, 0, sizeof(texture));
	check(rgb_to_int(r.texture.ceiling) == 0x646496,
		"ceiling RGB packs into 24-bit color");
	check(texture_pixel(&texture, 0, 0) == 0,
		"texture lookup rejects an unloaded texture");
	r.ray.wall_hit = 'y';
	check(wall_color(&r) == ((0x646496 >> 1) & 8355711),
		"y-side walls use the darker side color");
}

static void	test_ray_setup(void)
{
	t_render	r;

	reset_render(&r);
	r.player.x = 2.5;
	r.player.y = 2.5;
	r.player.dir_x = 0.0;
	r.player.dir_y = -1.0;
	r.player.plane_x = 0.66;
	r.player.plane_y = 0.0;

	init_ray(&r, 0);
	check(r.ray.dir_x < -0.5 && r.ray.dir_y < -0.9,
		"left screen column creates a ray left of center");

	init_ray(&r, WIN_WIDTH / 2);
	check(r.ray.dir_x == 0.0 && r.ray.dir_y == -1.0,
		"center screen column follows the camera direction");

	init_ray(&r, WIN_WIDTH - 1);
	check(r.ray.dir_x > 0.5 && r.ray.dir_y < -0.9,
		"right screen column creates a ray right of center");
}

static void	test_runtime_pixel_bounds(void)
{
	t_render	r;
	char		*image;

	reset_render(&r);
	r.width = WIN_WIDTH + 1;
	r.height = WIN_HEIGHT + 1;
	image = calloc(r.width * r.height, 4);
	if (!image)
	{
		check(0, "pixel bounds use runtime window dimensions");
		return ;
	}
	r.img.addrs = image;
	r.img.width = r.width;
	r.img.height = r.height;
	r.img.bits_per_pixel = 32;
	r.img.line_len = r.width * 4;
	put_pixel(&r, r.width - 1, r.height - 1, 0x123456);
	check(texture_pixel(&r.img, r.width - 1, r.height - 1) == 0x123456,
		"pixel bounds use runtime window dimensions");
	free(image);
}

static void	test_background_fill(void)
{
	t_render	r;
	char		*image;

	reset_render(&r);
	r.width = 2;
	r.height = 4;
	image = calloc(r.width * r.height, 4);
	if (!image)
	{
		check(0, "background fills ceiling and floor with converted colors");
		return ;
	}
	r.img.addrs = image;
	r.img.width = r.width;
	r.img.height = r.height;
	r.img.bits_per_pixel = 32;
	r.img.line_len = r.width * 4;
	render_background(&r);
	check(texture_pixel(&r.img, 0, 0) == 0x646496
		&& texture_pixel(&r.img, 1, 1) == 0x646496
		&& texture_pixel(&r.img, 0, 2) == 0x323232
		&& texture_pixel(&r.img, 1, 3) == 0x323232,
		"background fills ceiling and floor with converted colors");
	r.img.endian = 1;
	render_background(&r);
	check(texture_pixel(&r.img, 0, 0) == 0x646496
		&& texture_pixel(&r.img, 1, 3) == 0x323232,
		"background fill preserves colors in big-endian image buffers");
	free(image);
}

static void	test_dda_and_wall_height(void)
{
	t_render	r;

	reset_render(&r);
	r.player.x = 2.5;
	r.player.y = 2.5;
	r.player.dir_x = 0.0;
	r.player.dir_y = -1.0;
	r.player.plane_x = 0.66;
	r.player.plane_y = 0.0;
	r.texture.map[1][2] = '1';
	r.texture.map[2][1] = '1';
	r.texture.map[2][3] = '1';

	init_ray(&r, WIN_WIDTH / 2);
	perform_dda(&r);
	check(r.ray.wall_hit == 'y',
		"DDA records a y-side wall");
	check(r.ray.map_x == 2 && r.ray.map_y == 1,
		"DDA stops at the first north wall");

	calculate_wall_distance(&r);
	check(r.ray.perp_wall_dist > 0.0,
		"wall distance remains positive");
	check(r.ray.wall_texture == SO,
		"north-facing hit selects the south texture");

	r.player.pitch = 0;
	calculate_wall_distance(&r);
	check(r.ray.draw_start >= 0
		&& r.ray.draw_end >= r.ray.draw_start
		&& r.ray.draw_end < WIN_HEIGHT,
		"wall height is derived from perpendicular wall distance");
}

static void	test_no_fisheye_on_flat_wall(void)
{
	t_render	r;
	double		center_dist;
	int			center_x;

	reset_render(&r);
	r.player.x = 2.5;
	r.player.y = 2.5;
	r.player.dir_x = 0.0;
	r.player.dir_y = -1.0;
	r.player.plane_x = 0.66;
	r.player.plane_y = 0.0;
	r.texture.map[1][2] = '1';

	init_ray(&r, WIN_WIDTH / 2);
	perform_dda(&r);
	calculate_wall_distance(&r);
	center_dist = r.ray.perp_wall_dist;
	center_x = r.ray.map_x;

	init_ray(&r, 0);
	perform_dda(&r);
	calculate_wall_distance(&r);
	check(r.ray.wall_hit == 'y' && r.ray.map_y == 1
		&& r.ray.map_x == center_x,
		"center and edge rays hit the same flat wall");
	check(fabs(r.ray.perp_wall_dist - center_dist) < 0.000001,
		"flat wall distance remains constant across the screen");
}

static int	drawn_wall_pixel(t_render *r, char wall_hit, double dir_x,
		double dir_y, int wall_texture)
{
	char	*image;
	char	texture_data[16];
	int		i;
	int		color;

	memset(r, 0, sizeof(*r));
	r->width = WIN_WIDTH;
	r->height = WIN_HEIGHT;
	memset(texture_data, 0, sizeof(texture_data));
	image = calloc(WIN_WIDTH * WIN_HEIGHT, 4);
	if (!image)
		return (-1);
	i = 0;
	while (i < 4)
	{
		texture_data[i * 4 + 2] = 10 + i;
		i++;
	}
	r->img.addrs = image;
	r->img.width = WIN_WIDTH;
	r->img.height = WIN_HEIGHT;
	r->img.bits_per_pixel = 32;
	r->img.line_len = WIN_WIDTH * 4;
	r->ray.wall_hit = wall_hit;
	r->ray.dir_x = dir_x;
	r->ray.dir_y = dir_y;
	r->ray.wall_x = 0.25;
	r->ray.wall_texture = wall_texture;
	r->ray.draw_start = 0;
	r->ray.draw_end = 0;
	r->ray.projected_start = 0;
	r->ray.projected_height = 1;
	r->wall[wall_texture].ptr = texture_data;
	r->wall[wall_texture].addrs = texture_data;
	r->wall[wall_texture].width = 4;
	r->wall[wall_texture].height = 1;
	r->wall[wall_texture].bits_per_pixel = 32;
	r->wall[wall_texture].line_len = 16;
	draw_wall_column(r, 0);
	color = texture_pixel(&r->img, 0, 0);
	free(image);
	return (color);
}

static int	drawn_clipped_wall_pixel(t_render *r, int screen_y)
{
	char	*image;
	char	texture_data[16];
	int		i;
	int		color;

	memset(r, 0, sizeof(*r));
	r->width = WIN_WIDTH;
	r->height = WIN_HEIGHT;
	memset(texture_data, 0, sizeof(texture_data));
	image = calloc(WIN_WIDTH * WIN_HEIGHT, 4);
	if (!image)
		return (-1);
	i = 0;
	while (i < 4)
	{
		texture_data[i * 4] = i + 1;
		i++;
	}
	r->img.addrs = image;
	r->img.width = WIN_WIDTH;
	r->img.height = WIN_HEIGHT;
	r->img.bits_per_pixel = 32;
	r->img.line_len = WIN_WIDTH * 4;
	r->ray.wall_hit = 'y';
	r->ray.dir_y = -1.0;
	r->ray.wall_x = 0.25;
	r->ray.wall_texture = SO;
	r->ray.draw_start = 0;
	r->ray.draw_end = WIN_HEIGHT - 1;
	r->ray.projected_start = -300;
	r->ray.projected_height = 1200;
	r->wall[SO].ptr = texture_data;
	r->wall[SO].addrs = texture_data;
	r->wall[SO].width = 1;
	r->wall[SO].height = 4;
	r->wall[SO].bits_per_pixel = 32;
	r->wall[SO].line_len = 4;
	draw_wall_column(r, 0);
	color = texture_pixel(&r->img, 0, screen_y);
	free(image);
	return (color);
}

static void	test_clipped_wall_texture_coordinates(void)
{
	t_render	r;

	check(drawn_clipped_wall_pixel(&r, 0) == 2,
		"close clipped wall samples texture at its projected top offset");
	check(drawn_clipped_wall_pixel(&r, WIN_HEIGHT / 2) == 3,
		"close clipped wall keeps texture scale through screen center");
}

static void	test_wall_texture_orientation(void)
{
	t_render	r;

	check(drawn_wall_pixel(&r, 'y', 0.0, 1.0, NO) == (12 << 16),
		"north-facing texture is flipped horizontally");
	check(drawn_wall_pixel(&r, 'y', 0.0, -1.0, SO) == (11 << 16),
		"south-facing texture keeps its horizontal orientation");
	check(drawn_wall_pixel(&r, 'x', -1.0, 0.0, EA) == (12 << 16),
		"east-facing texture is flipped horizontally");
	check(drawn_wall_pixel(&r, 'x', 1.0, 0.0, WE) == (11 << 16),
		"west-facing texture keeps its horizontal orientation");
}

static void	test_movement_and_rotation(void)
{
	t_render	r;
	double		old_dir_x;
	double		old_dir_y;
	double		old_plane_x;
	double		old_plane_y;

	reset_render(&r);
	r.player.x = 2.5;
	r.player.y = 1.5;
	r.player.dir_x = 0.0;
	r.player.dir_y = -1.0;
	r.player.plane_x = 0.66;
	r.player.plane_y = 0.0;
	r.texture.map[1][2] = '1';
	r.texture.map[2][2] = '0';

	check(!is_walkable(&r, 2.5, 1.0),
		"wall coordinates are not walkable");
	check(is_walkable(&r, 2.5, 2.5),
		"floor coordinates are walkable");

	move_forward(&r, 0.1);
	check(r.player.y == 1.5,
		"forward movement is blocked when a radius crosses a wall");

	old_dir_x = r.player.dir_x;
	old_dir_y = r.player.dir_y;
	old_plane_x = r.player.plane_x;
	old_plane_y = r.player.plane_y;
	rotate_left(&r);
	rotate_right(&r);
	check(fabs(r.player.dir_x - old_dir_x) < 0.000001
		&& fabs(r.player.dir_y - old_dir_y) < 0.000001
		&& fabs(r.player.plane_x - old_plane_x) < 0.000001
		&& fabs(r.player.plane_y - old_plane_y) < 0.000001,
		"left/right rotation reverses back to the original view");

	adjust_pitch(&r, 1000);
	check(r.player.pitch == WIN_HEIGHT / 4,
		"pitch is capped at the upper limit");
	adjust_pitch(&r, -2000);
	check(r.player.pitch == -WIN_HEIGHT / 4,
		"pitch is capped at the lower limit");
}

int	main(void)
{
	test_colors();
	test_ray_setup();
	test_runtime_pixel_bounds();
	test_background_fill();
	test_dda_and_wall_height();
	test_no_fisheye_on_flat_wall();
	test_clipped_wall_texture_coordinates();
	test_wall_texture_orientation();
	test_movement_and_rotation();
	if (g_failures)
	{
		printf("%d renderer test(s) failed\n", g_failures);
		return (1);
	}
	printf("All renderer tests passed\n");
	return (0);
}
