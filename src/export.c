/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 16:19:23 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/17 16:46:06 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_export(int argc, char **argv, t_minishell *shell)
{
	int		i;
	char	*value;

	i = 0;
	while (++i < argc)
	{
		if (!ft_strchr(argv[i], '='))
			continue ;
		if (ft_strlen(ft_strchr(argv[i], '=')) <= 1)
			value = "";
		else
			value = ft_strchr(argv[i], '=') + 1;
		*ft_strchr(argv[i], '=') = 0;
		set_env(argv[i], value, &shell->bt_env);
	}
	free(shell->env);
	shell->env = update_env(shell);
	return (0);
}
