/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 12:42:49 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/12 16:12:09 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	skip_word(char *str, int *i)
{
	while (str[*i] && (get_state(str, &str[*i]) == S_NONE || get_state(str, &str[*i]) == S_DOUBLE || get_state(str, &str[*i]) == S_SINGLE))
	{
		if (get_state(str, &str[*i]) == S_NONE && (str[*i] == '>' || str[*i] == '<'))
			return (1);
		(*i)++;
	}
	return (0);
}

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

void	count_redir(char **strs)
{
	int	i;
	int	j;
	int	type;

	i = -1;
	while (strs[++i])
	{
		j = 0;
		while (strs[i][j])
		{
			if (get_state(strs[i], &strs[i][j]) == S_NONE && (strs[i][j] == '<' || strs[i][j] == '>'))
			{
				type = redir_type_2(&strs[i][j]);
				if (strs[i][j] == strs[i][j + 1])
					strs[i][j++] = -type;
				strs[i][j] = -type;
			}
			j++;
		}
	}
}

static char	*get_word(char *str)
{
	int	len;

	len = 0;
	skip_word(str, &len);
	return (ft_strndup(str, len));
}

char	**ft_strsdup(char **strs)
{
	char	**ret;
	int		count;
	int		i;

	count = ft_strslen(strs);
	ret = ft_calloc(count + 1, sizeof(char *));
	if (!ret)
		return (NULL);
	i = -1;
	while (++i < count)
	{
		ret[i] = ft_strdup(strs[i]);
		if (!ret[i])
			return (free_strs(ret), NULL);
	}
	return (ret);
}

int count_split(char **strs)
{
	int	i;
	int	j;
	int	count;

	i = -1;
	count = 0;
	while (strs[++i])
	{
		j = 0;
		while (strs[i][j])
		{
			if (get_state(strs[i], &strs[i][j]) == S_NONE && (strs[i][j] == '<' || strs[i][j] == '>'))
			{
				if (strs[i][j] == strs[i][j + 1])
					j++;
				count++;
				j++;
			}
			else
			{
				while (strs[i][j] && !(get_state(strs[i], &strs[i][j]) == S_NONE && (strs[i][j] == '<' || strs[i][j] == '>')))
					j++;
				count++;
			}
		}
	}
	return count;
}

int	fill_split(char **strs, char **split)
{
	int	i;
	int	j;
	int	k;
	int	h;

	i = -1;
	k = 0;
	while (strs[++i])
	{
		j = 0;
		while (strs[i][j])
		{
			if (get_state(strs[i], &strs[i][j]) == S_NONE && (strs[i][j] == '<' || strs[i][j] == '>'))
			{
				if (strs[i][j] == strs[i][j + 1])
				{
					split[k++] = ft_strndup(&strs[i][j], 2);
					if (!split[k - 1])
						return (free_strs(split), 0);
					j += 2;
				}
				else
				{
					split[k++] = ft_strndup(&strs[i][j], 1);
					if (!split[k - 1])
						return (free_strs(split), 0);
					j++;
				}
			}
			else
			{
				h = j;
				while (strs[i][j] && !(get_state(strs[i], &strs[i][j]) == S_NONE && (strs[i][j] == '<' || strs[i][j] == '>')))
					j++;
				split[k++] = ft_strndup(&strs[i][h], j - h);
				if (!split[k - 1])
					return (free_strs(split), 0);
			}
		}
	}
	return (1);
}

int	check_command(char **strs)
{
	int	i;
	int	j;

	i = -1;
	while (strs[++i])
	{
		if (is_redir(strs[i]) && (!strs[i + 1] || is_redir(strs[i + 1])))
			return (0);
	}
	return (1);
}

t_redir	*get_redirs_1(char **split)
{
	int		i;
	int		j;
	int		count;
	t_redir	*ret;

	i = -1;
	j = 0;
	while (split[++i])
	{
		if (is_redir(split[i]))
			j++;
	}
	ret = ft_calloc(j + 1, sizeof(t_redir));
	if (!ret)
		return (NULL);
	i = -1;
	j = 0;
	while (split[++i])
	{
		if (redir_type_1(split[i]))
		{
			ret[j].type = redir_type_1(split[i]);
			ret[j++].arg = ft_strdup(split[i + 1]);
			if (!ret[j - 1].arg)
				return (NULL); // TODO: free
		}
	}
	return (ret);
}

static char	**get_args(char **split, int *nb)
{
	int		i;
	int		j;
	int		count;
	char	**ret;

	i = -1;
	j = 0;
	while (split[++i])
	{
		if (is_redir(split[i]))
			i++;
		else
			j++;
	}
	*nb = j;
	ret = ft_calloc(j + 1, sizeof(char*));
	if (!ret)
		return (NULL);
	i = -1;
	j = 0;
	while (split[++i])
	{
		if (redir_type_2(split[i]))
			i++;
		else
		{
			ret[j] = ft_strdup(split[i]);
			if (!ret[j++]) 
				return (NULL);
		}
	}
	return (ret);
}

char	**get_redirs(char **strs, t_command *command)
{
	char	**args;
	char	**split;
	int		split_count;

	split_count  = count_split(strs); 
	split = ft_calloc(split_count + 1, sizeof(char *));
	if (!split)
		return (NULL);
	if (!fill_split(strs, split))
		return (NULL);
	int i;
	if (!check_command(split))
		return (printf("Parse error\n"), free_strs(split), NULL);
	command->redirs = get_redirs_1(split);
	if (!command->redirs)
		return (free_strs(split), NULL);
	args = get_args(split, &command->nb_args);
	if (!args)
		return (NULL);
	return (args);
}
