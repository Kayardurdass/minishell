/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 16:48:08 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/17 17:44:58 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_unset(int argc, char **argv, t_minishell *minishell)
{
	t_list	*prev;
	t_list	*current;
	int		i;

	i = 0;
	while (++i < argc)
	{
		current = minishell->bt_env;
		prev = current;
		while (current)
		{
			if (!ft_strncmp(current->content, argv[i], ft_strchr(current->content, '=') - (char*)current->content))
			{
				if (current != prev)
				{
					prev->next = current->next;
					printf("Prev: {%p, %s}, Current: {%p, %s}, Next: {%p, %s}\n", prev, (char*)prev->content, current, (char*)current->content, current->next, (char*)current->next->content);
					ft_lstdelone(current, free);
					break ;
				}
				else
				{
					ft_lstdelone(current, free);
					minishell->bt_env = NULL;
					return (0);
				}
			}
			prev = current;
			current = current->next;
		}
	}
	return (0);
}
