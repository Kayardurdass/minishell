/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   spaces.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 11:30:33 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/10 20:10:19 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_split_space(char *str)
{
	int	i;
	int	count;

	count = 1;
	i = 0;
	while (str[i])
	{
		while (str[i] && (get_state(str, &str[i]) == S_NONE || get_state(str, &str[i]) == S_DOUBLE || get_state(str, &str[i]) == S_SINGLE))
		{
			i++;
		}
		if (!str[i])
			break ;
		i++;
		count++;
	}
	return (count);
}

int	word_len(char *str)
{
	int	i;
	int	len;

	i = 0;
	len = 0;
	while (str[i] && (get_state(str, &str[i]) == S_NONE || get_state(str, &str[i]) == S_DOUBLE || get_state(str, &str[i]) == S_SINGLE))
	{
		len++;
		i++;
	}
	return (len);
}

char	**split_spaces(char *str)
{
	int		i;
	int		j;
	int		k;
	char	**ret;

	ret = ft_calloc(count_split_space(str) + 1, sizeof(char*));
	if (!ret)
		return (NULL);
	i = 0;
	j = 0;
	while (j < count_split_space(str))
	{
		ret[j] = ft_calloc(word_len(&str[i]) + 1, sizeof(char));
		if (!ret[j])
			return (free_strs(ret), ft_putstr_fd("mem error\n", 2), NULL);
		k = 0;
		while (str[i] && (get_state(str, &str[i]) == S_NONE || get_state(str, &str[i]) == S_DOUBLE || get_state(str, &str[i]) == S_SINGLE))
		{
			ret[j][k++] = str[i++];
		}
		//printf("Split space: %s\n", ret[j]);
		if (!str[i])
			break ;
		while (str[i] && (get_state(str, &str[i]) == S_SPACE))
		{
			i++;
		}
		j++;
	}
	return (ret);
}
