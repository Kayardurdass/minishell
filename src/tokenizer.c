/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 05:36:39 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/13 21:46:29 by uanglade         ###   ########.fr       */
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
	}
	else if (parser->token_count >= parser->token_cap)
	{
		tmp = parser->tokens;
		parser->tokens = ft_calloc(parser->token_cap * 2, sizeof(t_token));
		if (!parser->tokens)
			return (free(tmp), 0);
		ft_memcpy(parser->tokens, tmp, parser->token_cap * sizeof(t_token));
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
	int	i;
	char	**types_char;

	types_char = (char*[6]){"REDIR", "PIPE", "SPACE", "TEXT", "SQUOTED", "DQUOTED"};
	i = -1;
	printf("Token count: %d, cap: %d\n", parser->token_count, parser->token_cap);
	while (++i < parser->token_count)
	{
		printf("Token: {Type: %s, Value: %s}\n", types_char[parser->tokens[i].type], parser->tokens[i].value);
	}
}

void	free_tokens(t_parser *parser)
{
	int	i;

	i = -1;
	while (++i < parser->token_count)
		free(parser->tokens[i].value);
	free(parser->tokens);
}

int	normal_case(t_parser *parser, char *addr, int *index)
{
	int	i;

	if (*addr == '|')
		return ((*index)++,push_token(parser, (t_token){T_PIPE, ft_strdup("|")}));
	if (*addr == '<' || *addr == '>')
	{
		if (addr[0] == addr[1])
			return ((*index) += 2, push_token(parser, (t_token){T_REDIR, ft_strndup(addr, 2)}));
		return ((*index)++, push_token(parser, (t_token){T_REDIR, ft_strndup(addr, 1)}));
	}
	if (ft_isspace(*addr))
	{
		i = 0;
		while (ft_isspace(addr[i]))
			i++;
		return ((*index) += i, push_token(parser, (t_token){T_SPACE, ft_strdup(" ")}));
	}
	i = 0;
	while (get_state(addr, &addr[i]) == S_TEXT && !ft_isspace(addr[i]) && addr[i] != '|' && addr[i] != '<' && addr[i] != '>')
		i++;
	return ((*index) += i, push_token(parser, (t_token){T_TEXT, ft_strndup(addr, i)}));
}

int	double_case(t_parser *parser, char *addr, int *index)
{
	int	i;

	i = 0;
	while (get_state(addr, &addr[i]) == S_DOUBLE)
		i++;
	return ((*index) += i + 1, push_token(parser, (t_token){T_DQUOTED, ft_strndup(addr, i)}));
}

int	single_case(t_parser *parser, char *addr, int *index)
{
	int	i;

	i = 0;
	while (get_state(addr, &addr[i]) == S_SINGLE)
		i++;
	return ((*index) += i + 1, push_token(parser, (t_token){T_SQUOTED, ft_strndup(addr, i)}));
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
	free_tokens(parser);
	return (1);
}
