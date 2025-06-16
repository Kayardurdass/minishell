/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:06:51 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/16 22:44:26 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**get_path(char **env)
{
	char	**ret;
	int		i;

	i = -1;
	while (env[++i])
	{
		if (ft_strnstr(env[i], "PATH=", ft_strlen("PATH=")))
			break ;
	}
	if (!env[i])
		return (NULL);
	ret = ft_split(env[i] + ft_strlen("PATH="), ':');
	return (ret);
}

char	*get_cmd_path(char *cmd, char **env)
{
	char	*path;
	char	*temp;
	char	**cmd_paths;
	int		i;

	if (ft_strchr(cmd, '/'))
	{
		if (!access(cmd, X_OK))
			return (ft_strdup(cmd));
		else
			return (NULL);
	}
	i = -1;
	cmd_paths = get_path(env);
	while (cmd_paths && cmd_paths[++i])
	{
		temp = ft_strjoin(cmd_paths[i], "/");
		path = ft_strjoin(temp, cmd);
		free(temp);
		if (path && !access(path, X_OK))
			return (free_strs(cmd_paths), path);
		free(path);
	}
	return (free_strs(cmd_paths), NULL);
}

t_state	get_state(char *line, char *address)
{
	int		i;
	t_state	state;

	state = S_NONE;
	i = -1;
	while (&line[++i] != address + 1)
	{
		if (line[i] == '\"' && state == S_DOUBLE)
			state = S_NONE;
		else if (line[i] == '\"' && (state == S_NONE || state == S_SPACE))
			state = S_DOUBLE;
		if (line[i] == '\'' && state == S_SINGLE)
			state = S_NONE;
		else if (line[i] == '\'' && (state == S_NONE || state == S_SPACE))
			state = S_SINGLE;
		if (line[i] == ' ' && (state == S_SPACE || state == S_NONE))
			state = S_SPACE;
		else if (state != S_SINGLE && state != S_DOUBLE)
			state = S_NONE;
	}
	return (state);
}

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
	printf("Split count: %d\n", count);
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

int	count_split_spaces(char *line)
{
	int		count;
	int		i;
	t_state	state;

	i = 0;
	state = S_NONE;
	count = 1;
	while (line[i] && get_state(line, &line[i]) == S_SPACE)
		line[i++] = 0;
	while (line[++i])
	{
		state = get_state(line, &line[i]);
		if (state == S_SPACE)
		{
			count++;
			while (line[i] && get_state(line, &line[i]) == S_SPACE)
				line[i++] = 0;
		}
	}
	printf("COUNT: %d\n", count);
	return (count);
}

char	**remove_spaces(char *line)
{
	int		len;
	char	**split;
	int		i;
	int		j;
	int		count;

	len = ft_strlen(line);
	count = count_split_spaces(line);
	split = ft_calloc(count + 1, sizeof(char*));
	if (!split)
		return (NULL);
	i = 0;
	j = -1;
	while (line[i] == 0 && i < len)
		i++;
	while (++j < count)
	{
		split[j] = ft_strdup(&line[i]);
		if (!split[j])
			return (free_strs(split), NULL);
		i += ft_strlen(split[j]);
		while (line[i] == 0 && i < len)
			i++;
	}
	return (split);
}
//
// int	strslen(char **strs)
// {
// 	int	i;
// 	int	j;
// 	int	count;
//
// 	i = -1;
// 	while (strs[++i])
// 	{
// 		j = -1;
// 		while (strs[i][++j])
// 			count++;
// 	}
// 	return (count);
// }
//
// char	*combine_split(char **split)
// {
// 	char	*ret;
// 	int		count;
// 	int		i;
// 	int		j;
// 	int		k;
//
// 	count = strslen(split);
// 	ret = ft_calloc(count + 1, sizeof(char));
// 	i = -1;
// 	while (split[++i])
// 	{
// 		j = -1;
// 		k = -1;
// 		while (split[i][++j])
// 	}
// 	return (ret);
// }

int	count_redir_count(char **line)
{
	int		i;
	int		j;
	int		count;
	t_state	state;

	i = -1;
	count = 0;
	while (line[++i])
	{
		j = -1;
		while (line[i][++j])
		{
			state = get_state(line[i], &line[i][j]);
			if ((state == S_NONE || state == S_SPACE) && line[i][j] == '>' && line[i][j + 1] == '>')
			{
				count++;
				j++;
			}
			else if ((state == S_NONE || state == S_SPACE) && line[i][j] == '<' && line[i][j + 1] == '<')
			{
				count++;
				j++;
			}
			else if ((state == S_NONE || state == S_SPACE) && line[i][j] == '<' && line[i][j + 1] != '<')
				count++;
			else if ((state == S_NONE || state == S_SPACE) && line[i][j] == '>' && line[i][j + 1] != '>')
				count++;
		}
	}
	return (count);
}

char	**split_redirections(char **line)
{
	int		i;
	int		j;
	int		k;
	int		count;
	char	**split;

	count = count_redir_count(line);
	printf("Redir count: %d\n", count);
	i = -1;
	count = 0;
	// while (line[++i])
	// {
	// 	j = -1;
	// 	while (line[i][++j])
	// 	{
	// 		state = get_state(line[i], &line[i][j]);
	// 		if ((state == S_NONE || state == S_SPACE) && line[i][j] == '>' && line[i][j + 1] == '>')
	// 		{
	// 			count++;
	// 			j++;
	// 		}
	// 		else if ((state == S_NONE || state == S_SPACE) && line[i][j] == '<' && line[i][j + 1] == '<')
	// 		{
	// 			count++;
	// 			j++;
	// 		}
	// 		else if ((state == S_NONE || state == S_SPACE) && line[i][j] == '<' && line[i][j + 1] != '<')
	// 			count++;
	// 		else if ((state == S_NONE || state == S_SPACE) && line[i][j] == '>' && line[i][j + 1] != '>')
	// 			count++;
	// 	}
	// }
	return (NULL);
}

t_command	*parse_line(char *line, t_minishell *shell)
{
	char	**pipes_split;
	char	**space_split;
	int		i;
	int		j;

	pipes_split = split_line_pipes(line);
	if (!pipes_split)
		return (NULL);
	i = -1;
	while (pipes_split[++i])
	{
		printf("split pipes: %s\n", pipes_split[i]);
		j = -1;
		space_split = remove_spaces(pipes_split[i]);
		if (!space_split)
			return (free_strs(pipes_split), NULL);
		split_redirections(space_split);
		while (space_split[++j])
		{
			printf("\tSplit space: %s\n", space_split[j]);
		}
		free_strs(space_split);
	}
	free_strs(pipes_split);
	return (NULL);
}
