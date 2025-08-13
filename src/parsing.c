/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:06:51 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/13 05:43:12 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_state	get_state(char *line, char *address)
{
	int		i;
	t_state	state;

	state = S_NONE;
	i = -1;
	while (&line[++i] != address + 1)
	{
		if (line[i] == '\"' && state == S_DOUBLE)
			state = S_NONE;
		else if (line[i] == '\"' && (state == S_NONE || state == S_SPACE))
			state = S_DOUBLE;
		if (line[i] == '\'' && state == S_SINGLE)
			state = S_NONE;
		else if (line[i] == '\'' && (state == S_NONE || state == S_SPACE))
			state = S_SINGLE;
		if (line[i] == ' ' && (state == S_SPACE || state == S_NONE))
			state = S_SPACE;
		else if (state != S_SINGLE && state != S_DOUBLE)
			state = S_NONE;
	}
	return (state);
}

int	parse_line(char *line, t_minishell *shell)
{
	t_parser	parser;

	parser.token_cap = 0;
	parser.token_count = 0;
	return (0);
}
