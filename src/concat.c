/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   concat.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 19:35:38 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/15 21:53:12 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	concat_tokens(t_parser *parser)
{
	int		i;
	char	*tmp;
	char	*tmp1;
	t_type	type;

	i = -1;
	tmp = ft_calloc(1, sizeof(char));
	tmp1 = NULL;
	while (++i < parser->tokenized.count)
	{
		type = parser->tokenized.tokens[i].type;
		while (type == T_TEXT || type == T_SQUOTED || type == T_DQUOTED)
		{
			tmp1 = tmp;
			tmp = ft_strjoin(tmp, parser->tokenized.tokens[i].value);
			if (!tmp)
				return (free(tmp1), 0);
			free(tmp1);
			if (i + 1 >= parser->tokenized.count)
				break ;
			type = parser->tokenized.tokens[++i].type;
		}
		if (ft_strlen(tmp) > 0)
		{
			push_token(&parser->concat, (t_tok){T_TEXT, tmp});
			tmp = ft_calloc(1, sizeof(char));
		}
		if (type == T_PIPE || type == T_REDIR)
			push_token(&parser->concat, parser->tokenized.tokens[i]);
	}
	return (1);
}
