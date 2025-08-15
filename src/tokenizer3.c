/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer3.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 21:14:54 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/15 21:44:22 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	handle_case_text(t_token_l *tokens, t_tok token)
{
	int	i;
	int	j;

	i = 0;
	while (token.value[i])
	{
		if (ft_isspace(token.value[i]))
		{
			j = i;
			while (token.value[i] && ft_isspace(token.value[i]))
				i++;
			if (!push_token(tokens, (t_tok){T_SPACE, ft_strdup(" ")}))
				return (0);
		}
		else
		{
			j = i;
			while (token.value[i] && !ft_isspace(token.value[i]))
				i++;
			if (!push_token(tokens, (t_tok){T_TEXT, ft_strndup(&token.value[j], (i - j) + 1)}))
				return (0);
		}
	}
	free(token.value);
	return (1);
}

int	retokenize(t_parser *parser)
{
	int			i;
	t_tok		token;
	t_token_l	n_toks;

	i = -1;
	n_toks = (t_token_l){0};
	while (++i < parser->tokenized.count)
	{
		token = parser->tokenized.tokens[i];
		if (token.type == T_TEXT)
		{
			if (!handle_case_text(&n_toks, token))
				return (free_tokens(&n_toks), 0);
		}
		else
			push_token(&n_toks, token);
	}
	free(parser->tokenized.tokens);
	parser->tokenized = n_toks;
	return (1);
}
