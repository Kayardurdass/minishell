/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 05:36:39 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/15 21:30:27 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	push_token(t_token_l *tokens, t_tok token)
{
	t_tok	*tmp;

	if (!token.value)
		return (0);
	if (tokens->cap == 0)
	{
		tokens->tokens = ft_calloc(1, sizeof(t_tok));
		if (!tokens->tokens)
			return (0);
		tokens->tokens[0] = token;
		tokens->cap = 1;
		tokens->count = 1;
	}
	else if (tokens->count >= tokens->cap)
	{
		tmp = tokens->tokens;
		tokens->tokens = ft_calloc(tokens->cap * 2, sizeof(t_tok));
		if (!tokens->tokens)
			return (tokens->tokens = tmp, 0);
		ft_memcpy(tokens->tokens, tmp, tokens->cap * sizeof(t_tok));
		free(tmp);
		tokens->cap *= 2;
		tokens->tokens[tokens->count++] = token;
	}
	else
		tokens->tokens[tokens->count++] = token;
	return (1);
}

void	print_tokens(t_token_l *tokens)
{
	int		i;
	char	**types_char;

	types_char = (char *[6]){"REDIR", "PIPE", "SPACE", "TEXT", "SQUOTED",
		"DQUOTED"};
	i = -1;
	printf("Token count: %d, cap: %d\n", tokens->count,
		tokens->cap);
	while (++i < tokens->count)
	{
		printf("Token: {Type: %s, Value: %s}\n",
			types_char[tokens->tokens[i].type], tokens->tokens[i].value);
	}
}

void	free_tokens(t_token_l *tokens)
{
	int	i;

	i = -1;
	if (tokens->cap == 0)
		return ;
	while (++i < tokens->count)
		free(tokens->tokens[i].value);
	free(tokens->tokens);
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
			if (!normal_case(&parser->tokenized, &parser->start[i], &i))
				return (0);
		}
		if (get_state(parser->start, &parser->start[i]) == S_DOUBLE)
		{
			if (!double_case(&parser->tokenized, &parser->start[i], &i))
				return (0);
		}
		if (get_state(parser->start, &parser->start[i]) == S_SINGLE)
		{
			if (!single_case(&parser->tokenized, &parser->start[i], &i))
				return (0);
		}
	}
	return (1);
}
