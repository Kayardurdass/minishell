/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:06:51 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/13 01:36:56 by uanglade         ###   ########.fr       */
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

int	get_command_count(const char *line)
{
	int				i;
	t_parse_state	state;
	int				count;

	state = (t_parse_state){0};
	i = -1;
	count = 0;
	while (line[++i])
	{
		if (line[i] == '\'' && state.is_in_simple_quotes)
		{
			state = (t_parse_state){0};
		}
		else if (line[i] == '\'' && !state.is_in_double_quotes)
		{
			state = (t_parse_state){0};
			state.is_in_simple_quotes = 1;
		}
		else if (line[i] == '\"' && state.is_in_double_quotes)
		{
			state = (t_parse_state){0};
		}
		else if (line[i] == '\"' && !state.is_in_double_quotes)
		{
			state = (t_parse_state){0};
			state.is_in_double_quotes = 1;
		}
		else if (line[i] == ' ' && state.is_in_space)
			state = (t_parse_state){0};
		else if (line[i] == ' ' && !state.is_in_space && !state.is_in_double_quotes && !state.is_in_simple_quotes)
		{
			state = (t_parse_state){0};
			state.is_in_space = 1;
		}
		else if (line[i] == '|' && state.is_in_space)
		{
			count++;
			state = (t_parse_state){0};
			printf("| detected\n");
		}
		else if (line[i] == '<' && line[i + 1] == '<' && state.is_in_space)
		{
			count++;
			i++;
			state = (t_parse_state){0};
			printf("<< detected\n");
		}
		else if (line[i] == '<' && state.is_in_space)
		{
			count++;
			state = (t_parse_state){0};
			printf("< detected\n");
		}
		else if (line[i] == '>' && line[i + 1] == '>' && state.is_in_space)
		{
			count++;
			i++;
			state = (t_parse_state){0};
			printf(">> detected\n");
		}
		else if (line[i] == '>' && state.is_in_space)
		{
			count++;
			state = (t_parse_state){0};
			printf("> detected\n");
		}
		printf("State: simple: %d double: %d space: %d\n", state.is_in_simple_quotes, state.is_in_double_quotes, state.is_in_space);
	}
	return (count);
}

t_command	*parse_line(const char *line, t_minishell *shell)
{
	t_command	*commands;
	char		**command_split;

	printf("nb commands: %d\n", get_command_count(line));
	// command_split = ft_split(line, ' ');
	// if ((is_build_in(command_split[0], command_split[1]) >= 1))
	// {
	// 	commands.path = handle_string(command_split[1]);
	// 	printf("Build-In: %s\n", commands.path);
	// }
	// else
	// {
	// 	commands.path = get_cmd_path(command_split[0], shell->env);
	// 	printf("Command path: %s\n", commands.path);
	// }
	return (commands);
}
