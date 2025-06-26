/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/07 03:51:11 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/25 18:52:32 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"


size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
		i++;
	return (i);
}

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	j;

	if (!big || !little)
		return (NULL);
	if (ft_strlen(little) == 0)
		return ((char *)big);
	i = -1;
	while (big[++i] && i < len)
	{
		j = 0;
		while (little[j] == big[i + j] && little[j]
			&& big[i + j] && i + j < len)
			j++;
		if (j == ft_strlen(little))
			return ((char *)big + i);
	}
	return (NULL);
}

#include <stdlib.h>
#include <stdio.h>
int	main(int argc, char *argv[])
{
	(void)argc;
	printf("%s", ft_strnstr(argv[1], argv[2], atoi(argv[3])));
}
