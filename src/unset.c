/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 16:48:08 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/05 22:20:50 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_unset(int argc, char **argv, t_minishell *shell)
{
	t_list	*prev;
	t_list	*current;
	int		i;

	i = 0;
	while (++i < argc)
	{
		current = shell->bt_env;
		prev = current;
		while (current)
		{
			if (!ft_strncmp(current->content, argv[i], ft_strchr(current->content, '=') - (char*)current->content))
			{
				if (current != prev)
				{
					prev->next = current->next;
					ft_lstdelone(current, free);
					break ;
				}
				else
				{
					ft_lstdelone(current, free);
					shell->bt_env = NULL;
					return (0);
				}
			}
			prev = current;
			current = current->next;
		}
	}
	free(shell->env);
	shell->env = update_env(shell);
	return (0);
}
