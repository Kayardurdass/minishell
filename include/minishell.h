/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 15:25:36 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/17 17:12:13 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

/* Codes d'erreur standards */
#define EXIT_SUCCESS        0
#define EXIT_FAILURE        1
#define EXIT_MISUSE         2     // Mauvaise utilisation du builtin
#define EXIT_CANNOTEXEC     126   // Commande trouvée mais non exécutable
#define EXIT_NOTFOUND       127   // Commande non trouvée
#define EXIT_SIGBASE        128   // Base pour les signaux (128 + signum)

# include "libft.h"
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

typedef struct s_redir
{
	int		type; //  < > << >> || << = 1 || >> = 2 || >  = 3 || < = 4
	char	*arg; // file,EOF 
}	t_redir;

typedef struct s_exec
{
	pid_t	pid;
	int		fd;
	int		pipefd[2];
} t_exec;

typedef struct s_command
{
	char	*path;
	char	**args;
	t_redir	*redirs;
	int		nb_args;
	int		i_cmd;
	int		i_cmd_count;
	t_exec	exec;
}	t_command;

typedef struct s_minishell
{
	t_command	*commands;
	char		**env;
	char		*pwd;
	int			*fds;
	int			fd_count;
	int			command_count;
	t_list		*bt_env;
}	t_minishell;

typedef enum e_parse_state
{
	S_SINGLE,
	S_DOUBLE,
	S_SPACE,
	S_NONE
}	t_state;

// utils.c
void	free_strs(char **strs);
void	clean_shell_for_fork(t_minishell *minishell, t_command *command);
int	create_env(t_minishell *minishell);
char	**update_env(t_minishell *minishell);
int		set_env(char *key, char *value, t_list **env);
char	*get_env(char *key, t_list *env);

// parsing
int		parse_line(char *line, t_minishell *shell);
t_state	get_state(char *line, char *address);
char	**split_line_pipes(char *line);
char	**split_spaces(char *str);
char	**get_redirs(char **strs, t_command *command);
int		is_redir(char *line);
int		ft_strslen(char **strs);
int	unquote_args(char **args);

// parsing_handling.c
char	*handle_string(char *string);
void    handle_built_in(t_minishell *minishell);
void	handle_export(t_minishell *minishell, t_command *command);

// exec.c
void	exec_commands(t_command *commands, int nb_command, t_minishell *shell);

//builtins
int	builtin_echo(int argc, char **argv);
int	builtin_cd(int argc, char **argv, t_minishell *shell);
int	builtin_pwd(t_minishell *shell);
int	builtin_env(t_minishell *shell);
int	builtin_export(int argc, char **argv, t_minishell *shell);
int	builtin_unset(int argc, char **argv, t_minishell *minishell);

#endif
