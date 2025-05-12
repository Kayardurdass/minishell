/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:06:51 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/12 19:13:07 by nsaid            ###   ########.fr       */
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

t_command	parse_line(const char *line, t_minishell *shell)
{
	t_command	command;
	char		**command_split;

	command_split = ft_split(line, ' ');
	if ((is_build_in(command_split[0], command_split[1]) >= 1))
	{
		command.path = handle_string(command_split[1]);
		printf("Build-In: %s\n", command.path);
	}
	else
	{
		command.path = get_cmd_path(command_split[0], shell->env);
		printf("Command path: %s\n", command.path);
	}
	return (command);
}
