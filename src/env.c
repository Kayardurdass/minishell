/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 18:22:28 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/17 16:19:18 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print(void *str)
{
	printf("%s\n", (char*)str);
}

int	builtin_env(t_minishell *shell)
{
	ft_lstiter(shell->bt_env, &print);
	return (0);
}
