/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: isalem <isalem@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 22:27:22 by isalem            #+#    #+#             */
/*   Updated: 2025/09/15 23:29:26 by isalem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*read_chunk(int fd, char *res, char *tem, ssize_t *i)
{
	char	*tmp;

	tem = malloc(BUFFER_SIZE + 1);
	if (!tem)
		return (NULL);
	*i = read(fd, tem, BUFFER_SIZE);
	if (*i == 0)
	{
		tem[*i] = '\0';
		tmp = ft_strjoin(res, tem);
		free(res);
		free(tem);
		*i = 0;
		return (tmp);
	}
	if (*i == -1)
	{
		free(tem);
		return (NULL);
	}
	tem[*i] = '\0';
	tmp = ft_strjoin(res, tem);
	free(res);
	free(tem);
	return (tmp);
}

char	*buf(int fd, char *res)
{
	ssize_t	i;
	char	*tmp;
	char	*tem;

	i = 1;
	tem = NULL;
	if (!res)
		res = ft_strdup("");
	while (!ft_strchr(res, '\n') && i > 0)
	{
		tmp = read_chunk(fd, res, tem, &i);
		if (!tmp)
		{
			if (res)
				free(res);
			return (NULL);
		}
		res = tmp;
	}
	return (res);
}

char	*cut(char *res)
{
	size_t	i;
	char	*line;

	i = 0;
	if (!res || !res[0])
		return (NULL);
	while (res[i] != '\n' && res[i])
		i++;
	if (res[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (res[i] != '\n' && res[i])
	{
		line[i] = res[i];
		i++;
	}
	if (res[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

char	*new_res(char **res)
{
	char	*new_ress;
	size_t	i;

	i = 0;
	while (res[0][i] != '\n' && res[0][i])
		i++;
	if (res[0][i] == '\n')
		i++;
	new_ress = ft_substr(*res, i, ft_strlen(*res) - i);
	if (!new_ress)
	{
		free(*res);
		return (NULL);
	}
	free(*res);
	return (new_ress);
}

char	*get_next_line(int fd)
{
	static char	*res[1024];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	res[fd] = buf(fd, res[fd]);
	if (!res[fd])
		return (NULL);
	line = cut(res[fd]);
	if (!line)
	{
		free(res[fd]);
		res[fd] = NULL;
		return (NULL);
	}
	res[fd] = new_res(&res[fd]);
	return (line);
}
// #include <fcntl.h>
// #include <stdio.h>
// int main()
// {
// 	int fd = open("ee",O_RDONLY);
// 	char *l;

//     while (1)
//     {
//         l = get_next_line(fd);
//         if (l)
//             printf("%s",l);
//         else
//             break ;
//         free(l);
//     }
//     int fd2 = open("get_next_line.h",O_RDONLY);
//     l = get_next_line(fd2);
//     while (l)
//     {
//         printf("%s",l);
//         free(l);
//         l = get_next_line(fd2);
//     }
// }
