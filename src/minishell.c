/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 15:37:01 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/13 01:17:44 by uanglade         ###   ########.fr       */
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
		add_history(line);
		if (!line)
			break ;
		printf("Line: %s\n", line);
		shell.commands = parse_line(line, &shell);
		if (!shell.commands)
			return (ft_fprintf(2, "Failed to parse line\n"), 1);
		// exec_command(shell.commands, shell);
		free(line);
	}
}
