/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 16:05:41 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/11 18:05:53 by uanglade         ###   ########.fr       */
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

int		check_is_binaryexecutable()
{
	// if ce n'est pas path ( commandes simple comme ls grep) et est direct format
	//❗Cas 2 : commande avec un slash (ex: ./a.out, /usr/bin/wc)
//
// → Dans ce cas, le shell ne cherche PAS dans $PATH, il essaie directement d’exécuter ce chemin tel quel.
//
// Donc :
//
// ./a.out     ✅ exécuté directement
// /bin/ls     ✅ exécuté directement
// a.out       ❌ erreur si non trouvé dans `$PATH`
//
	return (0);
}

char	*find_path(char *cmd, char **envp)
{
	char	**directory;
	char	*testing;
	int		i;
	int		y;
	char	*temp;

	y = 0;
	i = 0;

	directory = ft_split(getenv("PATH"), ':');
	while (directory[i]) 
		i++;
	while (y < i)
	{
		temp = ft_strjoin(directory[y], "/");
		testing = ft_strjoin(temp, cmd);
		if(access(testing, X_OK) == 0)
			return (testing);
		free(testing);
		free(temp);
		temp = NULL;
		testing = NULL;
		y++;
	}
    return (NULL);
}

void exec_commands(t_command *commands, int nb_command, t_minishell *shell)
{
	int		i;
	pid_t 	pid;
	
	i = 0;
	while (i < nb_command) 
	{
		if(check_is_binaryexecutable())
		{
			;
		}
		else {
			commands[i].path = find_path(commands[i].args[0], shell->env);	
			//printf("%s\n", commands[i].path);
		}
		if(pipe(commands[i].fd) < 0)
			return;
		pid = fork();
		if (pid == -1)
			exit(1);
		if (pid == 0)
		{
			close(commands[i].fd[1]);
			dup2(commands[i].fd[0], STDIN_FILENO);
			close(commands[i].fd[0]);
			execve(commands[i].path, &commands[i].args[0], shell->env);
			printf("Exec failed\n");
		}
		close (commands[i].fd[0]);
		//handle_heredocs(&commands[0], pipe_fds);
		close(commands[i].fd[1]);
		wait(0);
		i++;
	}
}
