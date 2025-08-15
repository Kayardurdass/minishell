/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 00:27:53 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/15 21:04:26 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	var_length(char *var)
{
	int	i;

	i = 0;
	while (var[i] && (ft_isalnum(var[i]) || var[i] == '_'))
		i++;
	return (i);
}

int	expanded_length(t_tok token, t_list *env)
{
	int	i;
	int	len;

	i = -1;
	len = 0;
	while (token.value[++i])
	{
		if (token.value[i] == '$' && var_length(&token.value[i + 1]) != 0)
		{
			len += ft_strlen(get_env_n(&token.value[i + 1], var_length(&token.value[i + 1]), env));
			i += var_length(&token.value[i + 1]);
		}
		else
			len++;
	}
	return (len);
}

void	expand_token2(char *tmp, t_tok *token, t_list *env, int len)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (tmp[i])
	{
		if (tmp[i] == '$' && var_length(&tmp[i + 1]) != 0)
		{
			ft_strlcpy(&token->value[j], get_env_n(&tmp[i + 1], var_length(&tmp[i + 1]), env), len + 1);
			j += ft_strlen(get_env_n(&tmp[i + 1], var_length(&tmp[i + 1]), env));
			i += var_length(&tmp[i + 1]) + 1;
		}
		else
			token->value[j++] = tmp[i++];
	}
}

int	expand_token(t_tok *token, t_list *env)
{
	int		len;
	char	*tmp;

	len = expanded_length(*token, env);
	if (len != ft_strlen(token->value))
	{
		tmp = token->value;
		token->value = ft_calloc(len + 1, sizeof(char));
		if (!token->value)
			return (0);
		expand_token2(tmp, token, env, len);
		free(tmp);
	}
	return (1);
}

int	expand(t_parser *parser)
{
	int		i;
	int		j;
	t_type	type;
	char	*tmp;
	int		len;

	i = -1;
	while (++i < parser->tokenized.count)
	{
		type = parser->tokenized.tokens[i].type;
		if (type == T_TEXT || type == T_DQUOTED)
		{
			expand_token(&parser->tokenized.tokens[i], parser->env);
		}
	}
	return (1);
}
