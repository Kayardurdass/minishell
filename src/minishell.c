/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 15:37:01 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/24 21:17:42 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print(void *str)
{
	printf("env: %s\n", (char*)str);
}

int main(int ac, char **av, char **env)
{
	t_minishell	shell;
	char		*line;

	shell.env = env;
	handle_built_in(&shell);
	while (1)
	{
		line = readline("->");
		if (!line)
			break ;
		add_history(line);
		printf("Line: %s\n", line);
		parse_line(line, &shell);
		if (!strcmp(shell.commands->args[0].str, "export"))
		{
			handle_export(&shell, shell.commands);
			ft_lstiter(shell.bt_env, print);
		}
		// if (!shell.commands)
		// 	return (ft_fprintf(2, "Failed to parse line\n"), 1);
		// exec_command(shell.commands, shell);
		free(line);
	}
}
