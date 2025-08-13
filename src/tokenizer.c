/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 05:36:39 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/13 06:05:27 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	push_token(t_parser *parser, t_token token)
{
	t_token	*tmp;

	if (parser->token_cap == 0)
	{
		parser->tokens = ft_calloc(1, sizeof(t_token));
		if (!parser->tokens)
			return (0);
		parser->tokens[parser->token_cap++ + parser->token_count++] = token;
		return (1);
	}
	if (parser->token_count >= parser->token_cap)
	{
		tmp = ft_calloc(parser->token_cap * 2, sizeof(t_token));
		parser->token_cap *= 2;
		ft_memcpy(tmp, parser->tokens, sizeof(t_token));
		parser->token_count++;
	}
}

int	tokenize(char *str, t_parser *parser)
{
	int	i;

	i = 0;
	while (str[i])
	{
		
	}
	return (1);
}
