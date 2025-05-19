/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:06:51 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/19 05:33:56 by uanglade         ###   ########.fr       */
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

int	is_build_in(char *cmd, char *option)
{
	t_command	command;

	if (ft_strncmp(cmd, "echo", 10) == 0 && ft_strncmp(option, "-n", 10) == 0)
		return (command.i_cmd = 1);
	if (ft_strncmp(cmd, "cd", 10) == 0 && option)
		return (command.i_cmd = 2);
	if (ft_strncmp(cmd, "pwd", 10) == 0 && option == NULL)
		return (command.i_cmd = 3);
	if (ft_strncmp(cmd, "export", 10) == 0 && option == NULL)
		return (command.i_cmd = 4);
	if (ft_strncmp(cmd, "unset", 10) == 0 && option == NULL)
		return (command.i_cmd = 5);
	if (ft_strncmp(cmd, "env", 10) == 0 && option == NULL)
		return (command.i_cmd = 6);
	if (ft_strncmp(cmd, "exit", 10) == 0 && option == NULL)
		return (command.i_cmd = 7);
	return (0);
}

int	get_line_length(const char *line)
{
	int				i;
	t_parse_state	state;
	int				count;

	i = -1;
	count = 0;
	state = S_NONE;
	while (line[++i])
	{
		if (line[i] == ' ' && state != S_SINGLE_QUOTE && state != S_DOUBLE_QUOTE && state != S_SPACE)
			count++;
		if (line[i] == ' ' && state != S_DOUBLE_QUOTE && state != S_SINGLE_QUOTE)
			state = S_SPACE;
		else if (line[i] == '\'' && state != S_DOUBLE_QUOTE)
			state = (state == S_SINGLE_QUOTE) * S_NONE + (state != S_SINGLE_QUOTE) * S_SINGLE_QUOTE;
		else if (line[i] == '\"' && state != S_SINGLE_QUOTE)
			state = (state == S_DOUBLE_QUOTE) * S_NONE + (state != S_DOUBLE_QUOTE) * S_DOUBLE_QUOTE;
		else
			count++;
	}
	return (count);
}

int	get_command_count(const char *line)
{
	int				i;
	t_parse_state	state;
	int				count;

	i = -1;
	count = 1;
	state = S_NONE;
	while (line[++i])
	{
		if (line[i] == ' ' && state != S_SINGLE_QUOTE && state != S_DOUBLE_QUOTE && state != S_SPACE)
			count++;
		if (line[i] == ' ' && state != S_DOUBLE_QUOTE && state != S_SINGLE_QUOTE)
			state = S_SPACE;
		else if (line[i] == '\'' && state != S_DOUBLE_QUOTE)
			state = (state == S_SINGLE_QUOTE) * S_NONE + (state != S_SINGLE_QUOTE) * S_SINGLE_QUOTE;
		else if (line[i] == '\"' && state != S_SINGLE_QUOTE)
			state = (state == S_DOUBLE_QUOTE) * S_NONE + (state != S_DOUBLE_QUOTE) * S_DOUBLE_QUOTE;
	}
	return (count);
}

char	**split_oeoe(char *line, int len, int nb_args)
{
	char	**ret;
	int		i;
	int		j;

	ret = (char**)ft_calloc(nb_args + 1, sizeof(char*));
	if (!ret)
		return (NULL);
	i = 0;
	j = -1;
	while (i < len)
	{
		ret[++j] = ft_strdup(line + i);
		if (!ret[j])
			return (free_strs(ret), NULL);
		i += ft_strlen(ret[j]) + 1;
	}
	return (ret);
}

char	**get_line_unquoted(const char *line)
{
	int				i;
	t_parse_state	state;
	char			*ret;
	int				len;
	int				nb_split;
	int				j;

	len = get_line_length(line);
	ret = (char*)ft_calloc(len + 1, sizeof(char));
	if (!ret)
		return (NULL);
	i = -1;
	state = S_NONE;
	j = -1;
	nb_split = 1;
	while (line[++i])
	{
		if (line[i] == ' ' && state != S_SINGLE_QUOTE && state != S_DOUBLE_QUOTE && state != S_SPACE)
		{
			ret[++j] = '\0';
			nb_split++;
			state = S_SPACE;
		}
		else if (line[i] == ' ' && state != S_DOUBLE_QUOTE && state != S_SINGLE_QUOTE)
			state = S_SPACE;
		else if (line[i] == '\'' && state != S_DOUBLE_QUOTE)
			state = (state == S_SINGLE_QUOTE) * S_NONE + (state != S_SINGLE_QUOTE) * S_SINGLE_QUOTE;
		else if (line[i] == '\"' && state != S_SINGLE_QUOTE)
			state = (state == S_DOUBLE_QUOTE) * S_NONE + (state != S_DOUBLE_QUOTE) * S_DOUBLE_QUOTE;
		else
		{
			state = S_NONE;
			ret[++j] = line[i];
		}
	}
	printf("Line: %s\n", line);
	printf("nb_args: %d\n", nb_split);
	printf("len: %d\n", len);
	return (split_oeoe(ret, len, nb_split));
}

t_command	*parse_line(const char *line, t_minishell *shell)
{
	t_command	*commands;
	char		**command_split;
	int			command_count;
	int			i;

	command_split = get_line_unquoted(line);
	i = -1;
	while (command_split[++i])
		printf("args: %s\n", command_split[i]);
	return (commands);
}
