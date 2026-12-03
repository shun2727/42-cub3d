/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_texture_check.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/22 19:34:18 by syee              #+#    #+#             */
/*   Updated: 2026/12/03 21:11:13 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

/*
	if (!ft_strchr(str, '\n')) prevents from passing in the last line with null
	terminator to be fed into ft_strdup_nl
*/
void	read_file_txt(int *flag, char *str, t_texture *texture, int *txt_cnt)
{
	char	*txt_compare[7];
	int		x;

	init_txt_compare(txt_compare);
	if (!ft_strchr(str, '\n'))
	{
		mod_flag_fulfilled(flag, "Error : incomplete file\n", TEXTURE_ERROR);
		return ;
	}
	x = feed_texture(str, texture, txt_compare);
	if (x == 1 && *str != '\n')
		found_non_texture(str, flag);
	else
	{
		*txt_cnt = *txt_cnt * x;
		if ((*txt_cnt == 1000000 && vald_txt(texture) != 0) || *txt_cnt < 0)
			*flag = TEXTURE_ERROR;
		else if (*txt_cnt == 1000000 && vald_txt(texture) == 0)
			*flag = CHECKING_MAP_CONTENT;
	}
}

void	found_non_texture(char *str, int *flag)
{
	if (check_map_texture(str) == 0)
		ft_printf("Error : Map initialialized before texture\n");
	else
		ft_printf("Error : invalid values found in file : %s\n", str);
	*flag = TEXTURE_ERROR;
}
