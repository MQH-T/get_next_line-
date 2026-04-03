/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtran <mtran@student.42.fr>                #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-12-23 14:57:07 by mtran             #+#    #+#             */
/*   Updated: 2025-12-23 14:57:07 by mtran            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

void	*ft_calloc(size_t n, size_t size)
{
	unsigned char	*temp;
	size_t			i;

	i = 0;
	if (size != 0 && (n * size) / size != n)
		return (NULL);
	temp = malloc(sizeof(char) * n * size);
	if (!temp)
		return (NULL);
	while (i < n * size)
	{
		temp[i] = 0;
		i++;
	}
	return (temp);
}

char	*get_next_line(int fd)
{
	void		*buffer;
	char		*line;
	char		*clean_line;
	static char	*chunk;
	static int	fd2;

	if (!fd2)
		fd2 = fd;
	if (fd < 0 || BUFFER_SIZE <= 0 || fd != fd2)
		return (NULL);
	buffer = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (buffer == NULL)
		return (NULL);
	line = fill_line(fd, chunk, buffer);
	free(buffer);
	if (line == NULL)
	{
		chunk = NULL;
		return (NULL);
	}
	chunk = set_chunk(line);
	clean_line = set_line(line);
	free(line);
	fd2 = fd;
	return (clean_line);
}

char	*set_line(char *line_buffer)
{
	char			*line;
	unsigned long	i;

	i = 0;
	while (line_buffer[i] && line_buffer[i] != '\n')
		i++;
	line = ft_substr(line_buffer, 0, i + 1);
	if (line[0] == '\0')
	{
		free(line);
		line = NULL;
		return (NULL);
	}
	return (line);
}

char	*set_chunk(char *line_buffer)
{
	char			*left_tmp;
	unsigned long	i;

	i = 0;
	while (line_buffer[i] && line_buffer[i] != '\n')
	{
		i++;
	}
	if (i == ft_strlen(line_buffer))
		return (NULL);
	left_tmp = ft_substr(line_buffer, i + 1, ft_strlen(line_buffer) - i - 1);
	return (left_tmp);
}

char	*fill_line(int fd, char *chunk, char *buffer)
{
	char	*old_chunk;
	ssize_t	byte;

	if (!chunk)
		chunk = ft_strdup("");
	buffer[0] = '\0';
	while (!ft_strchr(chunk, '\n'))
	{
		byte = read(fd, buffer, BUFFER_SIZE);
		if (byte == -1)
		{
			free(chunk);
			chunk = NULL;
			return (NULL);
		}
		buffer[byte] = '\0';
		if (byte == 0)
			break ;
		old_chunk = chunk;
		chunk = ft_strjoin(old_chunk, buffer);
		if (!chunk)
			chunk = ft_strdup("");
		free(old_chunk);
	}
	return (chunk);
}

// int	main(void)
// {
// 	int i;
// 	char *tab;
// 	int a = 0;

// 	i = open("tefez.txt", O_RDONLY);

// 	while (a <=10)
// 	{
// 		tab = get_next_line(i);
// 		printf("%s", tab);
// 		free(tab);
// 		a++;
// 	}
// }