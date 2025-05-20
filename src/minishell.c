/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 15:37:01 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/20 04:28:38 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int main(int ac, char **av, char **env)
{
	t_minishell	shell;
	char		*line;

	shell.env = env;
	while (1)
	{
		line = readline("->");
		if (!line)
			break ;
		add_history(line);
		printf("Line: %s\n", line);
		shell.commands = parse_line(line, &shell);
		// if (!shell.commands)
		// 	return (ft_fprintf(2, "Failed to parse line\n"), 1);
		// exec_command(shell.commands, shell);
		free(line);
	}
}
