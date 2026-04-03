/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtran <mtran@student.42.fr>                #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-12-23 15:53:54 by mtran             #+#    #+#             */
/*   Updated: 2025-12-23 15:53:54 by mtran            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

char	*ft_strchr(const char *s, int c)
{
	size_t	i;
	char	c_chr;

	i = 0;
	c_chr = (char)c;
	while (s[i])
	{
		if (s[i] == c_chr)
			return ((char *)&s[i]);
		i++;
	}
	if (s[i] == c_chr)
		return ((char *)&s[i]);
	return (NULL);
}

size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	if (!s)
		return (0);
	while (s[len] != '\0')
	{
		len++;
	}
	return (len);
}

char	*ft_strjoin(char *s1, char *s2)
{
	size_t	len1;
	size_t	len2;
	size_t	i;
	size_t	j;
	char	*joined;

	i = 0;
	j = 0;
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	joined = (char *)malloc(len1 + len2 + 1);
	if (!joined)
		return (NULL);
	while (s1[i])
			joined[j++] = s1[i++];
	i = 0;
	while (s2[i])
			joined[j++] = s2[i++];
	joined[j] = 0;
	return (joined);
}

char	*ft_strdup(const char *s)
{
	size_t	i;
	size_t	len;
	char	*dup;

	i = 0;
	len = 0;
	while (s[len] != '\0')
		len++;
	dup = (char *)malloc(len + 1);
	if (dup == NULL)
		return (NULL);
	while (i <= len)
	{
		dup[i] = s[i];
		i++;
	}
	return (dup);
}

char	*ft_substr(const char *s, unsigned int start, size_t len)
{
	size_t	length;
	char	*sub;
	size_t	i;

	if (!s)
		return (NULL);
	i = 0;
	length = ft_strlen(s);
	if (start > length)
		return (ft_strdup(""));
	if ((len) > ft_strlen(s + start))
		len = ft_strlen(s + start);
	sub = ft_calloc(len + 1, sizeof(char));
	if (sub == NULL)
		return (NULL);
	while (i < (len))
	{
		sub[i] = s[start + i];
		i++;
	}
	return (sub);
}
