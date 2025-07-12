/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uanglade <uanglade@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 15:21:18 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/12 18:22:12 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_cd(int argc, char **argv, t_minishell *shell)
{
	char	path[PATH_MAX];

	if (argc < 2)
		return (fprintf(stderr, "please provide a path\n"), 1);
	printf("Cd: %s\n", argv[1]);
	if (chdir(argv[1]) == -1)
		return (fprintf(stderr, "could not access %s\n", argv[1]), EXIT_FAILURE);
	if (!getcwd(path, PATH_MAX))
		return (fprintf(stderr, "could not get new cwd\n"), EXIT_FAILURE);
	if (get_env("PWD", shell->bt_env))
		set_env("OLD_PWD", get_env("PWD", shell->bt_env), &shell->bt_env);
	set_env("PWD", path, &shell->bt_env);
	free(shell->env);
	shell->env = update_env(shell);
	return (1);
}
