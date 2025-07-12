/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 15:37:01 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/12 15:04:56 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int ac, char **av, char **env)
{
	t_minishell	shell;
	char		*line;

	shell.env = env;
	shell.commands->exec = 0;
	while (1)
	{
		line = readline(">");
		if (!line)
			break ;
		add_history(line);
		//printf("Line: %s\n", line);
		parse_line(line, &shell);
		int i = 0;
		while (i < shell.command_count)
		{
			printf("Command %d\n", i);
			//printf("path %s\n", shell.commands[i].path);
			for (int j = 0; shell.commands[i].args[j]; j++)
				printf("args %d %s\n", j, shell.commands[i].args[j]);
			int	y;
			y = 0;
				while (shell.commands[i].redirs[y].arg)
				{
					printf("file %s\n", shell.commands[i].redirs[y].arg);
					printf("type %d\n", shell.commands[i].redirs[y].type);
					y++;
				}
			i++;
		}
		//handle_built_in(&shell);
		if (!shell.commands)
			return (ft_fprintf(2, "Failed to parse line\n"), 1);
		exec_commands(shell.commands, shell.command_count, &shell);
		free(line);
	}
}
