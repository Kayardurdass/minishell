/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:06:51 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/14 04:50:40 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_state	get_state(char *line, char *address)
{
	int		i;
	t_state	state;

	if (*address == '\0')
		return (S_ERROR);
	state = S_TEXT;
	i = -1;
	while (&line[++i] != address + 1)
	{
		if (line[i] == '\"' && state == S_DOUBLE)
			state = S_TEXT;
		else if (line[i] == '\"' && state == S_TEXT)
			state = S_DOUBLE;
		if (line[i] == '\'' && state == S_SINGLE)
			state = S_TEXT;
		else if (line[i] == '\'' && state == S_TEXT)
			state = S_SINGLE;
		if (state != S_SINGLE && state != S_DOUBLE)
			state = S_TEXT;
	}
	return (state);
}

int	parse_line(char *line, t_minishell *shell)
{
	t_parser	parser;

	parser.start = line;
	parser.token_cap = 0;
	parser.token_count = 0;
	parser.env = shell->bt_env;
	if (!tokenize(&parser))
		return (free_tokens(&parser), 0);
	if (!analize_tokens(&parser))
		return (free_tokens(&parser), 0);
	if (!expand(&parser))
		return (free_tokens(&parser), 0);
	print_tokens(&parser);
	free_tokens(&parser);
	return (1);
}
