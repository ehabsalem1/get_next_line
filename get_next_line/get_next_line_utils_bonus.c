/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: isalem <isalem@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 22:31:27 by isalem            #+#    #+#             */
/*   Updated: 2025/09/15 23:27:50 by isalem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_strchr(const char *s, int c)
{
	int		i;
	char	w;

	i = 0;
	w = (char)c;
	if (!s)
		return (NULL);
	while (s[i])
	{
		if (s[i] == w)
			return ((char *)&s[i]);
		i++;
	}
	if (w == '\0')
		return ((char *)&s[i]);
	else
		return (NULL);
}

size_t	ft_strlen(char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
		i++;
	return (i);
}

char	*ft_strdup(const char *s)
{
	char	*c;
	int		i;
	int		l;

	l = 0;
	i = 0;
	if (!s)
		return (NULL);
	while (s[l])
		l++;
	c = (char *)malloc(sizeof(char) * (l + 1));
	if (c == NULL)
		return (NULL);
	while (i < l)
	{
		c[i] = s[i];
		i++;
	}
	c[i] = '\0';
	return (c);
}

char	*ft_strjoin(char *s1, char *s2)
{
	char	*s;
	size_t	s1len;
	size_t	s2len;
	size_t	i;

	i = -1;
	if (!s1)
		return (ft_strdup(s2));
	if (!s2)
		return (ft_strdup(s1));
	s1len = ft_strlen(s1);
	s2len = ft_strlen(s2);
	s = (char *)malloc(s1len + s2len + 1);
	if (!s)
		return (NULL);
	while (++i < s1len)
		s[i] = s1[i];
	i = -1;
	while (++i < s2len)
		s[i + s1len] = s2[i];
	s[i + s1len] = '\0';
	return (s);
}

char	*ft_substr(char *s, size_t start, size_t len)
{
	char	*substr;
	size_t	slen;
	size_t	i;

	if (!s)
		return (NULL);
	slen = ft_strlen(s);
	if (start >= slen)
		return (ft_strdup(""));
	if (len > slen - start)
		len = slen - start;
	substr = (char *)malloc(len + 1);
	if (!substr)
		return (NULL);
	i = 0;
	while (i < len)
	{
		substr[i] = s[start + i];
		i++;
	}
	substr[i] = '\0';
	return (substr);
}
