/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 16:05:41 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/10 19:28:46 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_heredoc(char *delimiter, char **output)
{
	int		i;
	char	*line;
	char	*tmp;

	line = readline(">>");
	while (ft_strncmp(line, delimiter, ft_strlen(line)))
	{
		tmp = *output;
		*output = ft_calloc(ft_strlen(tmp) + ft_strlen(line) + 2, sizeof(char));
		ft_strlcpy(*output, tmp, ft_strlen(tmp) + ft_strlen(line) + 2);
		ft_strlcpy(*output + ft_strlen(*output), line, ft_strlen(tmp) + ft_strlen(line) + 2);
		(*output)[ft_strlen(tmp) + ft_strlen(line)] = '\n';
		free(tmp);
		free(line);
		line = readline(">>");
	}
}

void	handle_heredocs(t_command *command, int fd[2])
{
	int		i;
	char	*output;
	//
	// i = -1;
	// output = NULL;
	// while (command->args[++i].str)
	// {
	// 	if (command->args[i].is_redir && !ft_strncmp(command->args[i].str, "<<", 2))
	// 	{
	// 		handle_heredoc(command->args[i + 1].str, &output);
	// 		i++;
	// 	}
	// }
	// write(fd[1], output, ft_strlen(output));
}

char	*get_cmd_path(char *cmd, char **env)
{
	char	*path;
	char	*temp;
	char	**cmd_paths;
	char	*tmp;
	int		i;

	if (ft_strchr(cmd, '/'))
	{
		if (!access(cmd, X_OK))
			return (ft_strdup(cmd));
		else
			return (NULL);
	}
	i = -1;
	tmp = getenv("PATH");
	if (!tmp)
		return (NULL);
	cmd_paths = ft_split(tmp, ':');
	if (!cmd_paths)
		return (NULL);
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

char	**get_args(t_command *command, t_minishell *shell)
{
	char	**args;
	int		i;
	int		count;
	int		j;
	//
	// i = -1;
	// count = 0;
	// while (command->args[++i].str)
	// {
	// 	if (command->args[i].is_redir)
	// 	{
	// 		i++;
	// 		continue ;
	// 	}
	// 	count++;
	// }
	// args = ft_calloc(count + 1, sizeof(char*));
	// if (!args)
	// 	return (NULL);
	// i = -1;
	// j = -1;
	// while (command->args[++i].str)
	// {
	// 	if (command->args[i].is_redir)
	// 	{
	// 		i++;
	// 		continue ;
	// 	}
	// 	if (!command->path)
	// 	{
	// 		command->path = get_cmd_path(command->args[i].str, shell->env);
	// 	}
	// 	args[++j] = command->args[i].str;
	// }
	return (args);
}

void exec_commands(t_command *commands, int nb_command, t_minishell *shell)
{
	int		pipe_fds[2];
	int		pid;
	char	**args;
	int		i;

	args = get_args(&commands[0], shell);
	if(pipe(pipe_fds) < 0)
	{
		return;
	}
	pid = fork();
	if (pid == -1)
		exit(1);
	if (!pid)
	{
		close(pipe_fds[1]);
		dup2(pipe_fds[0], STDIN_FILENO);
		close(pipe_fds[0]);
		execve(commands[0].path, args, shell->env);
		printf("Exec failed\n");
	}
	close (pipe_fds[0]);
	handle_heredocs(&commands[0], pipe_fds);
	close(pipe_fds[1]);
	wait(0);
}
