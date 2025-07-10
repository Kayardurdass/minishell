/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 11:09:31 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/10 20:10:09 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_split_pipes(char *line)
{
	t_state	state;
	int		i;
	int		count;

	state = S_NONE;
	i = -1;
	count = 1;
	while (line[++i])
	{
		state = get_state(line, &line[i]);
		if ((state == S_SPACE || state == S_NONE) && line[i] == '|')
		{
			line[i] = 0;
			count++;
		}
	}
	return (count);
}

char	**split_line_pipes(char *line)
{
	int		count;
	char	**split;
	int		i;
	int		j;
	t_state	state;

	count = count_split_pipes(line);
	//printf("Split count: %d\n", count);
	split = ft_calloc(count + 1, sizeof(char*));
	if (!split)
		return (NULL);
	j = -1;
	i = 0;
	while (++j < count)
	{
		split[j] = ft_strtrim(&line[i], " ");
		if (!split[j])
			return (free_strs(split), NULL);
		i += ft_strlen(&line[i]) + 1;
	}
	return (split);
}
