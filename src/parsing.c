/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:06:51 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/04 16:43:20 by uanglade         ###   ########.fr       */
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

t_command	parse_line(const char *line, t_minishell *shell)
{
	t_command	command;
	char		**command_split;
	
	command_split = ft_split(line, ' ');
	command.path = get_cmd_path(command_split[0], shell->env);
	printf("Command path: %s\n", command.path);
	return (command);
}
