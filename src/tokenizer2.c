/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 00:24:19 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/15 19:41:25 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	normal_case(t_token_l *tokens, char *a, int *i)
{
	int	j;

	if (*a == '|')
		return ((*i)++, push_token(tokens, (t_tok){T_PIPE, ft_strdup("|")}));
	if (*a == '<' || *a == '>')
	{
		if (a[0] == a[1])
			return ((*i) += 2, push_token(tokens,
					(t_tok){T_REDIR, ft_strndup(a, 2)}));
		return ((*i)++, push_token(tokens,
				(t_tok){T_REDIR, ft_strndup(a, 1)}));
	}
	if (ft_isspace(*a))
	{
		j = 0;
		while (ft_isspace(a[j]))
			j++;
		return ((*i) += j, push_token(tokens,
				(t_tok){T_SPACE, ft_strdup(" ")}));
	}
	j = 0;
	while (get_state(a, &a[j]) == S_TEXT
		&& !ft_isspace(a[j]) && a[j] != '|' && a[j] != '<' && a[j] != '>')
		j++;
	return ((*i) += j, push_token(tokens, (t_tok){T_TEXT, ft_strndup(a, j)}));
}

int	double_case(t_token_l *tokens, char *addr, int *index)
{
	int	i;

	i = 1;
	while (get_state(addr, &addr[i]) == S_DOUBLE)
		i++;
	if (addr[i] != '\"')
		return (0);
	(*index) += i + 1;
	return (push_token(tokens, (t_tok){T_DQUOTED, ft_strndup(addr + 1, i - 1)}));
}

int	single_case(t_token_l *rokens, char *addr, int *index)
{
	int	i;

	i = 1;
	while (get_state(addr, &addr[i]) == S_SINGLE)
		i++;
	if (addr[i] != '\'')
		return (0);
	(*index) += i + 1;
	return (push_token(rokens, (t_tok){T_SQUOTED, ft_strndup(addr + 1, i - 1)}));
}
