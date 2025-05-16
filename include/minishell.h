/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 15:25:36 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/16 23:46:47 by nsaid            ###   ########.fr       */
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
	char		**env;
	char		*pwd;
	int			*fds;
	int			fd_count;
	int			*pids;
	int			command_count;
	t_command	*commands;
}	t_minishell;

typedef struct s_parse_state
{
	int	is_in_space;
	int	is_in_simple_quotes;
	int	is_in_double_quotes;
	int	is_in_word;
	int	min;
	int	max;
	int	length;
}	t_parse_state;

typedef struct s_all
{
	t_parse_state *parse_state;
	t_minishell *minishell;
	t_command *command;
} t_all;


// utils.c
void	free_strs(char **strs);
void	clean_shell_for_fork(t_minishell *minishell, t_command *command);

// parsing.c
t_command	*parse_line(const char *line, t_minishell *shell);

// parsing_handling.c
char	*handle_string(int i_cmd, char *option, char *arg);

// exec.c
void	exec_commands(t_command *commands, int nb_command, t_minishell shell);

#endif
