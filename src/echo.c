/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 15:23:59 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/12 15:42:04 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_echo(int argc, char **argv)
{
	int	i;
	int	new_line;

	i = 0;
	new_line = strcmp(argv[1], "-n");
	if (!new_line)
		i++;
	while (++i < argc)
	{
		printf("%s", argv[i]);
		if (i + 1 < argc)
			printf(" ");
	}
	if (new_line)
		printf("\n");
	return (0);
}
