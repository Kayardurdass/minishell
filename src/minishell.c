/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 15:37:01 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/12 15:55:53 by uanglade         ###   ########.fr       */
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
		printf("Line: %s\n", line);
		parse_line(line, &shell);
		free(line);
	}
}
