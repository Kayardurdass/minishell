/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 15:37:01 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/25 20:55:49 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int ac, char **av, char **env)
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
		parse_line(line, &shell);
		handle_built_in(&shell);
		// if (!shell.commands)
		// 	return (ft_fprintf(2, "Failed to parse line\n"), 1);
		// exec_command(shell.commands, shell);
		free(line);
	}
}
