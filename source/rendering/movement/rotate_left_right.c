/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_left_right.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/01 18:09:27 by selow             #+#    #+#             */
/*   Updated: 2026/12/21 19:22:49 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"

int	rotate_left(t_render *r)
{
	return (rotate_by(r, -0.1));
}

int	rotate_right(t_render *r)
{
	return (rotate_by(r, 0.1));
}
