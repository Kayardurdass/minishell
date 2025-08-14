/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 17:12:49 by nsaid             #+#    #+#             */
/*   Updated: 2025/08/14 01:36:32 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	create_env(t_minishell *minishell)
{
	int		i;
	t_list	*new;

	i = 0;
	minishell->bt_env = NULL;
	while (minishell->env[++i])
	{
		new = ft_lstnew(ft_strdup(minishell->env[i]));
		if (!new)
			return (0);
		ft_lstadd_back(&minishell->bt_env, new);
	}
	return (1);
}

char	**update_env(t_minishell *minishell)
{
	t_list	*current;
	char	**env;
	int		len;
	int		i;

	if (!minishell->env[0])
		return (NULL);
	current = minishell->bt_env;
	len = ft_lstsize(current);
	env = ft_calloc(len + 1, sizeof(char*));
	if (!env)
		return (NULL);
	i = -1;
	while (++i < len)
	{
		env[i] = ft_strdup((char*)current->content);
		if (!env[i])
			return (free_strs(env), NULL);
		current = current->next;
	}
	return (env);
}

int	set_env(char *key, char *value, t_list **env)
{
	t_list	*current;
	char	*final;
	t_list	*new;

	if (!key || !value)
		return (0);
	final = ft_calloc(ft_strlen(key) + ft_strlen(value) + 2, sizeof(char));
	if (!final)
		return (0);
	ft_strlcpy(final, key, ft_strlen(key) + ft_strlen(value) + 2);
	final[ft_strlen(key)] = '=';
	ft_strlcpy(&final[ft_strlen(key) + 1], value, ft_strlen(key) + ft_strlen(value) + 2);
	current = *env;
	while (current)
	{
		if (!ft_strncmp(current->content, key, ft_strchr(current->content, '=') - (char*)current->content))
		{
			current->content = final;
			return (1);
		}
		current = current->next;
	}
	new = ft_lstnew(final);
	ft_lstadd_back(env, new);
	return (1);
}

char	*get_env_n(char *key, int n, t_list *env)
{
	t_list	*current;

	current = env;
	while (current)
	{
		if (!ft_strncmp(current->content, key, ft_strchr(current->content, '=') - (char*)current->content) &&
			!ft_strncmp(current->content, key, n))
		{
			return (ft_strchr(current->content, '=') + 1);
		}
		current = current->next;
	}
	return (NULL);
}

char	*get_env(char *key, t_list *env)
{
	t_list	*current;

	current = env;
	while (current)
	{
		if (!ft_strncmp(current->content, key, ft_strchr(current->content, '=') - (char*)current->content) &&
			!ft_strncmp(current->content, key, ft_strlen(key)))
		{
			return (ft_strchr(current->content, '=') + 1);
		}
		current = current->next;
	}
	return (NULL);
}
