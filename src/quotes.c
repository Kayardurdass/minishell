/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quotes.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 16:55:37 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/05 17:53:30 by uanglade         ###   ########.fr       */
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
		len += ft_strlen(getenv(var_name));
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
	}
	return (len);
}

int	fill_arg(char *arg_in, char *arg_out, int *ij)
{
	int		len;
	char	*var_name;

	len = 0;
	if (arg_in[ij[0]] == '$')
	{
		var_name = get_word(&arg_in[ij[0] + 1]);
		if (!var_name)
			return (0);
		ij[0] += ft_strlen(var_name);
		ft_strlcpy(&arg_out[ij[1]], getenv(var_name), ft_strlen(getenv(var_name)));
		ij[1] += ft_strlen(getenv(var_name));
		free(var_name);
	}
	else
		arg_out[ij[1]++] = arg_in[ij[0]++];
	return (1);
}

int	unquote_arg(char **arg_ptr)
{
	char	*arg;
	int		i;
	int		j;
	int		len;

	arg = *arg_ptr;
	len = unquoted_len(arg);
	if (len == 0)
		return (0);
	*arg_ptr = ft_calloc(len, sizeof(char));
	i = -1;
	j = 0;
	while (arg[++i])
	{
		if (get_state(arg, &arg[i]) == S_NONE && !fill_arg(arg, *arg_ptr, (int[]){i, j}))
			return (0);
		if (get_state(arg, &arg[i]) == S_SINGLE)
		{
			while (arg[i] && get_state(arg, &arg[++i]) == S_SINGLE && arg[i] != '\'')
				(*arg_ptr)[j++] = arg[i];
		}
		if (get_state(arg, &arg[i]) == S_DOUBLE)
		{
			while (arg[i] && get_state(arg, &arg[++i]) == S_DOUBLE && arg[i] != '\"')
			{
				if (!fill_arg(arg, *arg_ptr, (int[]){i, j}))
					return (0);
			}
		}
	}
	return (1);
}

int	unquote_args(char **args)
{
	int	i;
	int	j;

	i = -1;
	while (args[++i])
	{
		if (!unquote_arg(&args[i]))
			return (0);
		printf("\targ: %s\n", args[i]);
	}
	return (1);
}
