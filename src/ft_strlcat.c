/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/11 18:51:03 by nsaid             #+#    #+#             */
/*   Updated: 2024/12/02 11:19:06 by nsaid            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dest, const char *src, size_t size)
{
	size_t	i;
	size_t	j;
	size_t	dest_len;
	size_t	src_len;

	i = 0;
	j = 0;
	dest_len = 0;
	src_len = ft_strlen((char *)src);
	while (dest[i] != '\0' && i < size)
	{
		i++;
	}
	dest_len = i;
	if (dest_len < size)
	{
		while (src[j] != '\0' && (dest_len + j) < size - 1)
		{
			dest[dest_len + j] = src[j];
			j++;
		}
		dest[dest_len + j] = '\0';
	}
	return (dest_len + src_len);
}

/*int main(void)
{
	char dest[50] = "cladestination";
	char src[] = "bjr les amis";

	printf("%d\n", ft_strlcat(dest, src, 10));
	printf("%s, %s\n", dest, src);

	return (0);
}*/
