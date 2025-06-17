/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:39:23 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/17 02:10:46 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_strs(char **strs)
{
	int	i;

	i = -1;
	while (strs[++i])
		free(strs[i]);
	free(strs);
}

void	close_all(t_minishell *minishell)
{
	int	i;

	i = -1;
	while (++i < minishell->fd_count)
		close(minishell->fds[i]);
}

void	clean_command(t_command *command)
{
	free(command->path);
	// free_strs(command->args);
}

void	clean_shell_for_fork(t_minishell *minishell, t_command *command)
{
	int	i;

	i = -1;
	close_all(minishell);
	while (++i < minishell->command_count)
	{
		if (minishell->commands + i != command)
			clean_command(minishell->commands + i);
	}
}
