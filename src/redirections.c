/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 12:42:49 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/13 02:38:00 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	redir_type_1(char *line)
{
	if (!ft_strncmp(line, "<<", 2))
		return (1);
	if (!ft_strncmp(line, ">>", 2))
		return (2);
	if (!ft_strncmp(line, ">", 1))
		return (3);
	if (!ft_strncmp(line, "<", 1))
		return (4);
	return (0);
}

int	redir_type_2(char *line)
{
	if (!ft_strncmp(line, "<<", ft_strlen(line)))
		return (1);
	if (!ft_strncmp(line, ">>", ft_strlen(line)))
		return (2);
	if (!ft_strncmp(line, ">", ft_strlen(line)))
		return (3);
	if (!ft_strncmp(line, "<", ft_strlen(line)))
		return (4);
	return (0);
}

int	count_redirs1(char *str)
{
	int	count;
	int	i;

	i = 0;
	count = 0;
	while (str[i])
	{
		if (get_state(str, &str[i]) == S_NONE && (str[i] == '<' || str[i] == '>'))
		{
			if (str[i] == str[i + 1])
				i++;
			count++;
		}
		i++;
	}
	return (count);
}

int	count_redirs(char **strs)
{
	int	i;
	int	count;

	i = -1;
	count = 0;
	while (strs[++i])
	{
		count += count_redirs1(strs[i]);
	}
	return (count);
}

int	get_redirs2(char *str, t_redir *redir, int *j)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (get_state(str, &str[i]) == S_NONE && (str[i] == '<' || str[i] == '>'))
		{
			if (str[i] == str[i + 1])
				i++;
		}
		i++;
	}
	return (1);
}

t_redir	*get_redirs(char **strs)
{
	t_redir	*ret;
	int		redir_count;
	int		i;
	int		j;

	redir_count = count_redirs(strs);
	ret = ft_calloc(redir_count, sizeof(t_redir));
	if (!ret)
		return (NULL);
	i = -1;
	j = 0;
	while (strs[++i])
	{
		if (!get_redirs2(strs[i], &ret[j], &j))
		{
			return (free(ret), NULL); //TODO: free redirs good
		}
	}
	return (ret);
}
