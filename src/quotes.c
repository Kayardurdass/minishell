/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quotes.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 16:55:37 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/10 20:09:59 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	word_length(char *str)
{
	int	len;
	int	i;

	i = -1;
	len = 0;
	while (str[++i])
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			break ;
		len++;
	}
	return (len);
}

char	*get_word(char *str)
{
	int		word_len;
	char	*word;

	word_len = word_length(str);
	word = ft_strndup(str, word_len);
	return (word);
}

int	arg_len(char *arg, int *i)
{
	int		len;
	char	*var_name;

	len = 0;
	if (arg[*i] == '$')
	{
		var_name = get_word(&arg[*i + 1]);
		if (!var_name)
			return (0);
		*i += ft_strlen(var_name);
		if (getenv(var_name))
			len += ft_strlen(getenv(var_name)) + 1;
		free(var_name);
	}
	else
		len++;
	return (len);
}

int	unquoted_len(char *arg)
{
	int		i;
	int		len;
	char	*var_name;
	
	i = -1;
	len = 0;
	while (arg[++i])
	{
		if (get_state(arg, &arg[i]) == S_NONE)
			len += arg_len(arg, &i);
		if (get_state(arg, &arg[i]) == S_SINGLE)
		{
			while (arg[i] && get_state(arg, &arg[++i]) == S_SINGLE && arg[i] != '\'')
				len++;
		}
		if (get_state(arg, &arg[i]) == S_DOUBLE)
		{
			while (arg[i] && get_state(arg, &arg[++i]) == S_DOUBLE && arg[i] != '\"')
			{
				len += arg_len(arg, &i);
			}
		}
		if (!arg[i])
			break ;
	}
	return (len);
}

int	fill_arg(char *a_in, char *a_out, int *i, int *j)
{
	int		len;
	char	*name;

	len = 0;
	if ((get_state(a_in, &a_in[*i]) == S_DOUBLE && a_in[*i] == '\"')
		|| get_state(a_in, &a_in[*i]) == S_NONE && (a_in[*i] == '\"'
		|| a_in[*i] == '\''))
		return ((*i)++, 1);
	if (a_in[*i] == '$')
	{
		name = get_word(&a_in[*i + 1]);
		if (!name)
			return (0);
		*i += ft_strlen(name) + 1;
		if (getenv(name))
		{
			ft_strlcpy(&a_out[*j], getenv(name), ft_strlen(getenv(name)) + 1);
			*j += ft_strlen(getenv(name)) + 1;
		}
		free(name);
	}
	else
		a_out[(*j)++] = a_in[(*i)++];
	return (1);
}

int	unquote_arg(char *arg_in, char *arg_out)
{
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (arg_in[i])
	{
		if (get_state(arg_in, &arg_in[i]) == S_NONE && !fill_arg(arg_in, arg_out, &i, &j))
			return (0);
		while (arg_in[i] && get_state(arg_in, &arg_in[i]) == S_SINGLE)
		{
			if (arg_in[i] != '\'')
				arg_out[j++] = arg_in[i++];
			else
				i++;
		}
		if (get_state(arg_in, &arg_in[i]) == S_DOUBLE)
		{
			if (!fill_arg(arg_in, arg_out, &i, &j))
				return (0);
		}
	}
	return (1);
}

int	unquote_args(char **args)
{
	int		i;
	int		j;
	int		len;
	char	*tmp;

	i = -1;
	while (args[++i])
	{
		len = unquoted_len(args[i]);
		tmp = ft_calloc(len + 1, sizeof(char));
		if (!unquote_arg(args[i], tmp))
			return (args[i] = tmp, free_strs(args), 0);
		args[i] = tmp;
		//printf("\targ: %s\n", args[i]);
	}
	return (1);
}
