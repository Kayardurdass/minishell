/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   analize.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 04:22:21 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/15 19:50:38 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	analize_tokens(t_token_l *tokens)
{
	int		i;
	t_tok	t;
	t_tok	n;

	i = -1;
	while (++i < tokens->count)
	{
		if (tokens->tokens[i].type == T_SPACE)
			i++;
		t = (t_tok){.type = T_ERROR, .value = NULL};
		if (i < tokens->count)
			t = tokens->tokens[i];
		if (i + 1 < tokens->count && tokens->tokens[i + 1].type
			== T_SPACE)
			i++;
		n = (t_tok){.type = T_ERROR, .value = NULL};
		if (i + 1 < tokens->count)
			n = tokens->tokens[i + 1];
		if (t.type == T_PIPE && (n.type == T_PIPE || n.type == T_ERROR))
			return (0);
		if (t.type == T_REDIR && n.type != T_TEXT && n.type != T_DQUOTED
			&& n.type != T_SQUOTED)
			return (0);
	}
	return (1);
}
