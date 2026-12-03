/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: syee <syee@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 19:27:24 by syee              #+#    #+#             */
/*   Updated: 2026/12/03 20:09:37 by syee             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	read_file(char *file, t_texture *texture)
{
	int		file_fd;
	int		txt_cnt;
	char	*str;
	int		flag;

	txt_cnt = 1;
	flag = CHECKING_FILE_TEXTURE;
	file_fd = open(file, O_RDONLY);
	if (file_fd == -1)
		return (ft_printf("Error : Unable to open file\n"), -1);
	str = get_next_line(file_fd);
	if (!str)
		return (ft_printf("Error : Empty file\n"), -1);
	while (str != NULL)
	{
		if (flag == CHECKING_FILE_TEXTURE)
			read_file_txt(&flag, str, texture, &txt_cnt);
		else if (flag == CHECKING_MAP_CONTENT && txt_cnt == 1000000)
			read_file_map(&flag, str, texture);
		free(str);
		str = get_next_line(file_fd);
	}
	close(file_fd);
	return (flag_check(&flag, texture));
}

int	flag_check(int *flag, t_texture *texture)
{
	if (*flag == CHECKING_MAP_CONTENT)
	{
		if (validate_map(&texture->map, texture) == 0)
			*flag = FULFILLED_FILE;
		else
			*flag = MAP_ERROR;
	}
	if (*flag == TEXTURE_ERROR || *flag == MAP_ERROR)
	{
		printf("ERROR\n");
		return (free_texture(texture), -1);
	}
	else if (*flag == CHECKING_FILE_TEXTURE)
	{
		printf("Error : Incomplete textures\n");
		return (free_texture(texture), -1);
	}
	else if (*flag == FULFILLED_FILE)
	{
		printf("Running cub3D.... \n");
		free_texture(texture);
	}
	return (0);
}
