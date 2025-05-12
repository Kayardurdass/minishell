/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 15:25:36 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/12 19:30:17 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft.h"
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>

typedef struct s_command
{
	char	*path;
	char	**args;
	int		i_cmd;
	int		fd_in[2];
	int		fd_out[2];
}	t_command;

typedef struct s_minishell
{
	char	**env;
	char	*pwd;
}	t_minishell;

// utils.c
void	free_strs(char **strs);

// parsing.c
t_command	parse_line(const char *line, t_minishell *shell);

// parsing_handling.c
char	*handle_string(char *string);

// exec.c
void	exec_command(t_command *commands, t_minishell shell);

#endif
