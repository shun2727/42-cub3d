/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 18:09:34 by selow             #+#    #+#             */
/*   Updated: 2026/12/21 19:25:10 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# include "cub3D.h"
# include "libft.h"
# include <stdio.h>
# include <sys/time.h>

# include <math.h>
# include <mlx.h>

// window size for rendering owo
# define MAX_RENDER_WIDTH 2024
# define MAX_RENDER_HEIGHT 1768

// keycodes
# define KEY_W		119
# define KEY_S		115
# define KEY_A		97
# define KEY_D		100
# define KEY_Q		113
# define KEY_E		101
# define KEY_LEFT	65361
# define KEY_RIGHT	65363
# define KEY_ESC	65307
# define KEY_PRESS		2
# define KEY_RELEASE	3
# define MOUSE_MOVE		6
# define CLOSE			17
# define MOUSE_BUTTON1	1
# define KEY_PRESS_MASK 1
# define KEY_RELEASE_MASK 2
# define MOUSE_MOVE_MASK 64

# define GRID_CELL_SIZE 64

# define PI 3.1415926535
# define FOV 1.0471975512

// hooks.c
# define MOVE_SPEED 4.8
# define TURN_SPEED 3.144
# define MAX_FRAME_DELTA 0.05

// image and window
typedef struct s_img
{
	void	*ptr;
	char	*addrs;
	int		line_len;
	int		bits_per_pixel;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_window
{
	void	*mlx;
	void	*mlx_win;
}	t_window;

// player and controls
typedef struct s_player
{
	double	x;
	double	y;
	double	pitch;
	int		mouse_locked;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

typedef struct s_controls
{
	int	forward;
	int	backward;
	int	left;
	int	right;
	int	turn_left;
	int	turn_right;
}	t_controls;

// raycasting
typedef struct s_ray
{
	double	side_dist_x;
	double	side_dist_y;
	double	delta_dist_x;
	double	delta_dist_y;
	double	camera_x;
	double	perp_wall_dist;
	double	wall_x;
	int		map_x;
	int		map_y;
	int		step_x;
	int		step_y;
	double	dir_x;
	double	dir_y;
	int		draw_start;
	int		draw_end;
	int		projected_start;
	int		projected_height;
	int		texture_x;
	int		texture_y;
	int		wall_texture;
	double	plane_len;
	double	plane_x;
	double	plane_y;
	char	wall_hit;
}	t_ray;

// renderer state
typedef struct s_render
{
	t_texture	texture;
	t_player	player;
	t_controls	controls;
	t_ray		ray;
	int			width;
	int			height;
	t_window	win;
	t_img		img;
	t_img		wall[4];
}	t_render;

// wall drawing
typedef struct s_wall_col
{
	t_render	*r;
	t_img		*texture;
	int			x;
	int			y;
	int			texture_x;
	int			texture_fast;
	double		texture_pos;
	double		texture_step;
}	t_wall_col;

// graphics
// colors.c
int		rgb_to_int(int rgb[3]);
int		wall_color(t_render *r);
int		texture_pixel(t_img *texture, int x, int y);
// draw.c
void	render_background(t_render *r);
void	draw_wall_column(t_render *r, int x);
// draw_wall.c
void	flip_texture_x(t_render *r, t_img *texture, int *texture_x);
void	init_wall_col(t_wall_col *c, t_render *r, t_img *texture);
void	draw_wall_pixel_fast(t_wall_col *c, int texture_y);
void	draw_wall_pixel(t_wall_col *c);
// fill_background_row.c
void	fill_background_row(t_render *r, int y, int color);
// put_pixel.c
void	put_pixel(t_render *r, int x, int y, int color);
// render.c
int		render(t_texture *t);

// initialization
// init.c
void	init_renderer_side(t_render *r, t_texture *t, char *title);
// init_helper.c
void	init_player_dir(t_render *r, t_texture *t);

// input
// hooks.c
int		key_hook(int keycode, t_render *r);
int		key_release_hook(int keycode, t_render *r);
int		mouse_button_hook(int button, int x, int y, t_render *r);
int		update_held_keys(t_render *r);
int		mouse_hook(int x, int y, t_render *r);
// hooks_helper.c
int		close_window(t_render *r);
void	set_key_state(int keycode, t_render *r, int pressed);
void	move_player(t_render *r, double distance, double delta_time);

// movement
// move.c
int		move_forward(t_render *r, double distance);
int		move_backward(t_render *r, double distance);
int		move_left(t_render *r, double distance);
int		move_right(t_render *r, double distance);
// movement.c
int		is_walkable(t_render *r, double x, double y);
int		can_move_to(t_render *r, double x, double y);
int		rotate_by(t_render *r, double angle);
void	adjust_pitch(t_render *r, double amount);
// rotate_left_right.c
int		rotate_left(t_render *r);
int		rotate_right(t_render *r);

// raycasting
// shoot_rays.c
void	init_ray(t_render *r, int x);
void	perform_dda(t_render *r);
void	calculate_wall_distance(t_render *r);

#endif
