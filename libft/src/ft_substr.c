/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/07 05:30:02 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/18 22:53:39 by nsaid            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/libft.h"
#include <stdio.h>

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	unsigned int	i;
	unsigned int	j;
	char			*ret;

	ret = NULL;
	if (!s)
		return (NULL);
	if (len <= 0 || ft_strlen(s) < start)
		return (ft_calloc(1, 1));
	if (start + len > ft_strlen(s))
		ret = (char *)ft_calloc((ft_strlen(s) - start + 1), sizeof(char));
	else
		ret = (char *)ft_calloc(len + 1, sizeof(char));
	if (!ret)
		return (NULL);
	i = start;
	j = -1;
	while (i < start + len && s[i])
		ret[++j] = s[i++];
	return (ret);
}
