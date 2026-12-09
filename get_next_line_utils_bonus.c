/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaooli2 <joaooli2@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:41:11 by joaooli2          #+#    #+#             */
/*   Updated: 2026/12/07 21:41:31 by joaooli2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *str)
{
	size_t	num;

	if (!str)
		return (0);
	num = 0;
	while (str[num])
		num++;
	return (num);
}

void	*ft_calloc(size_t count, size_t size)
{
	unsigned char	*tmp;
	size_t			i;

	i = 0;
	tmp = malloc(count * size);
	if (!tmp)
		return (NULL);
	while (i < count * size)
		tmp[i++] = 0;
	return (tmp);
}

unsigned int	ft_findsep(char *s)
{
	size_t	i;

	i = 0;
	while (s && s[i] && s[i] != '\n')
		i++;
	return (s && s[i] == '\n');
}

char	*ft_strjoin(const char *s1, const char *s2)
{
	size_t	i;
	size_t	z;
	char	*res;

	i = 0;
	z = 0;
	res = ft_calloc((ft_strlen((char *)s1)
				+ ft_strlen((char *)s2) + 1), sizeof(char));
	if (!res)
		return (NULL);
	while (s1 && s1[i])
	{
		res[i] = s1[i];
		i++;
	}
	while (s2 && s2[z])
	{
		res[i] = s2[z];
		i++;
		z++;
	}
	res[i] = 0;
	return (res);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*str;
	size_t	i;
	size_t	s_len;

	if (!s)
		return (NULL);
	s_len = 0;
	while (s[s_len])
		s_len++;
	if (start >= ft_strlen(s))
		return (NULL);
	if (len > s_len - start)
		len = s_len - start;
	str = ft_calloc(len + 1, sizeof(char));
	if (!str)
		return (NULL);
	i = 0;
	while (i < len)
	{
		str[i] = s[start + i];
		i++;
	}
	return (str);
}
/* 
int	main(void)
{
	char	*teste = "getter robo";
	printf("%s\n", teste);
	teste = ft_calloc(ft_strlen(teste), sizeof(char));
	printf("%s\n", teste);
	return (0);
} */