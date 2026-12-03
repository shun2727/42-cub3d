/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mod_flag_fulfilled.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 17:27:56 by syee              #+#    #+#             */
/*   Updated: 2026/11/30 16:24:42 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	mod_flag_fulfilled(int *flag, char *str, t_fulfilled_flag fulfil_enum)
{
	ft_printf(str);
	*flag = fulfil_enum;
}
