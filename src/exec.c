/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 16:05:41 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/17 02:10:34 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void exec_commands(t_command *commands, int nb_command, t_minishell shell)
{
	int	i;
	int	pid;

	i = -1;
	while (++i < nb_command)
	{
		pid = fork();
		if (pid == -1)
			return (ft_fprintf(2, "failed to fork process\n"), (void)0);
		if (!pid)
		{
			if (commands[i].fd_in[0] == -1 || commands[i].fd_out[1] == -1)
				return (ft_fprintf(2, "invalid fd\n"), (void)0);
			dup2(commands[i].fd_in[0], STDIN_FILENO);
			dup2(commands[i].fd_out[1], STDOUT_FILENO);
			clean_shell_for_fork(&shell, commands + i);
			// execve(commands[i].path, commands->args, shell.env);
			ft_fprintf(2, "AHCACA\n");
		}
	}
}
