/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 16:05:41 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/05 22:23:05 by uanglade         ###   ########.fr       */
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

void	handle_heredocs(t_command *commands)
{
	if (commands->redirs->type != 4)
		return;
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
	// if c'est path ( commandes simple comme ls grep) et est direct format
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

int	handle_redirection(t_command *commands)
{
	int	fd;

	if (commands->redirs->type == 4) // < stdin 0, entree/lecture 
	{
		fd = open(commands->redirs->arg, O_RDONLY);	
		if (fd == -1) 
			 exit(EXIT_FAILURE);
		dup2(fd, 0);
		close(fd);
	}
	else if (commands->redirs->type == 3) // > stdout 1, sortie/ecriture
	{
		fd = open(commands->redirs->arg, O_CREAT | O_TRUNC | O_WRONLY, 0644);
		if (fd == -1)
			exit(EXIT_FAILURE);
		dup2(fd, 1);
		close(fd);
	}
	else if (commands->redirs->type == 2) // >> stdout 2, sortie/ecriture
	{
		fd = open(commands->redirs->arg, O_CREAT | O_APPEND | O_WRONLY, 0644);
		if (fd == -1)
			exit(EXIT_FAILURE);
		dup2(fd, 1);
		close(fd);
	}
	else if (commands->redirs->type == 1)
	{
		handle_heredocs(commands);
	}
	else {
		return (0);
	}
	return (1);
}

int		handle_pipe(t_command *commands, int i, int nb_command)
{
	if (nb_command == 1)
		return (0);	

	if (i == 0)  // first cmd
	{
		dup2(commands[i].exec.pipefd[1], 1);
		close(commands[i].exec.pipefd[1]);
		close(commands[i].exec.pipefd[0]);
		return (1);
	}
	if ((i + 1) == nb_command) // last cmd
	{
		dup2(commands[i - 1].exec.pipefd[0], 0);
		close(commands[i - 1].exec.pipefd[0]);
		close(commands[i - 1].exec.pipefd[1]);
		return (1);
	}
	dup2(commands[i - 1].exec.pipefd[0], 0);
	dup2(commands[i].exec.pipefd[1], 1);

	close(commands[i - 1].exec.pipefd[0]);
	close(commands[i - 1].exec.pipefd[1]);
	close(commands[i].exec.pipefd[1]);
	close(commands[i].exec.pipefd[0]);
	return (1);
}

int	is_builtin(char *arg)
{
	if (!ft_strncmp(arg, "echo", ft_strlen(arg)))
		return (1);
	if (!ft_strncmp(arg, "cd", ft_strlen(arg)))
		return (2);
	if (!ft_strncmp(arg, "export", ft_strlen(arg)))
		return (3);
	if (!ft_strncmp(arg, "pwd", ft_strlen(arg)))
		return (4);
	if (!ft_strncmp(arg, "unset", ft_strlen(arg)))
		return (5);
	if (!ft_strncmp(arg, "env", ft_strlen(arg)))
		return (6);
	if (!ft_strncmp(arg, "exit", ft_strlen(arg)))
		return (7);
	return (0);
}

int	exec_builtins(t_command *command, t_minishell *shell, int type)
{
	if (type == 1)
		return (builtin_echo(command->nb_args, command->args));
	if (type == 2)
		return (builtin_cd(command->nb_args, command->args, shell));
	if (type == 3)
		return (builtin_export(command->nb_args, command->args, shell));
	if (type == 4)
		return (builtin_pwd(shell));
	if (type == 5)
		return (builtin_unset(command->nb_args, command->args, shell));
	if (type == 6)
		return (builtin_env(shell));
	if (type == 7)
		return (exit(0), 0);
	return (0);
}

void exec_commands(t_command *commands, int nb_command, t_minishell *shell)
{
	int		i;
	int		builtin;
	
	i = 0;
	while (i < nb_command)
	{
		if( i < (nb_command - 1))
		{
			if (pipe(commands[i].exec.pipefd) == -1)
			{
				printf("%d", commands[i].exec.pipefd[0]);
				exit(EXIT_FAILURE);
			}
		}
		builtin = is_builtin(commands[i].args[0]);
		if (builtin == 2 || builtin == 3 || builtin == 5 || builtin == 7)
		{
			exec_builtins(&commands[i], shell, builtin);
		}
		else
		{
			commands[i].exec.pid = fork();
			if (commands[i].exec.pid == -1)
				exit(EXIT_FAILURE);
			if (commands[i].exec.pid == 0)
			{
				if (builtin)
				{
					exit(exec_builtins(&commands[i], shell, builtin));
				}
				commands[i].path = get_cmd_path(commands[i].args[0], shell->env);
				if (handle_redirection(&commands[i]) == 1)
				{
					execve(commands[i].path, &commands[i].args[0], shell->env);
				}
				else if(handle_pipe(commands,i ,nb_command))
				{
					execve(commands[i].path, &commands[i].args[0], shell->env);
				}
				else
					execve(commands[i].path, &commands[i].args[0], shell->env);
				printf("Exec failed\n");
			}
			else
				if (i > 0) 
				{
					close(commands[i - 1].exec.pipefd[0]);
					close(commands[i - 1].exec.pipefd[1]);
				}
		}
		i++;
	}
	i = 0;
	while ( i < nb_command)
	{
		// waitpid(commands[i].exec.pid, NULL, -1);
		wait(0);
		i++;
	}
}
