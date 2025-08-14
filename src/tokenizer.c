/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 05:36:39 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/14 03:40:40 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	push_token(t_parser *parser, t_tok token)
{
	t_tok	*tmp;

	if (!token.value)
		return (0);
	if (parser->token_cap == 0)
	{
		parser->tokens = ft_calloc(1, sizeof(t_tok));
		if (!parser->tokens)
			return (0);
		parser->tokens[0] = token;
		parser->token_cap = 1;
		parser->token_count = 1;
	}
	else if (parser->token_count >= parser->token_cap)
	{
		tmp = parser->tokens;
		parser->tokens = ft_calloc(parser->token_cap * 2, sizeof(t_tok));
		if (!parser->tokens)
			return (parser->tokens = tmp, 0);
		ft_memcpy(parser->tokens, tmp, parser->token_cap * sizeof(t_tok));
		free(tmp);
		parser->token_cap *= 2;
		parser->tokens[parser->token_count++] = token;
	}
	else
		parser->tokens[parser->token_count++] = token;
	return (1);
}

void	print_tokens(t_parser *parser)
{
	int		i;
	char	**types_char;

	types_char = (char *[6]){"REDIR", "PIPE", "SPACE", "TEXT", "SQUOTED",
		"DQUOTED"};
	i = -1;
	printf("Token count: %d, cap: %d\n", parser->token_count,
		parser->token_cap);
	while (++i < parser->token_count)
	{
		printf("Token: {Type: %s, Value: %s}\n",
			types_char[parser->tokens[i].type], parser->tokens[i].value);
	}
}

void	free_tokens(t_parser *parser)
{
	int	i;

	i = -1;
	if (parser->token_cap == 0)
		return ;
	while (++i < parser->token_count)
		free(parser->tokens[i].value);
	free(parser->tokens);
}


int	tokenize(t_parser *parser)
{
	int	i;
	int	j;

	i = 0;
	while (parser->start[i])
	{
		if (get_state(parser->start, &parser->start[i]) == S_TEXT)
		{
			if (!normal_case(parser, &parser->start[i], &i))
				return (0);
		}
		if (get_state(parser->start, &parser->start[i]) == S_DOUBLE)
		{
			if (!double_case(parser, &parser->start[i], &i))
				return (0);
		}
		if (get_state(parser->start, &parser->start[i]) == S_SINGLE)
		{
			if (!single_case(parser, &parser->start[i], &i))
				return (0);
		}
	}
	print_tokens(parser);
	return (1);
}
