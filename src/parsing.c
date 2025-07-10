/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:06:51 by uanglade          #+#    #+#             */
/*   Updated: 2025/07/10 23:17:38 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_state	get_state(char *line, char *address)
{
	int		i;
	t_state	state;

	state = S_NONE;
	i = -1;
	while (&line[++i] != address + 1)
	{
		if (line[i] == '\"' && state == S_DOUBLE)
			state = S_NONE;
		else if (line[i] == '\"' && (state == S_NONE || state == S_SPACE))
			state = S_DOUBLE;
		if (line[i] == '\'' && state == S_SINGLE)
			state = S_NONE;
		else if (line[i] == '\'' && (state == S_NONE || state == S_SPACE))
			state = S_SINGLE;
		if (line[i] == ' ' && (state == S_SPACE || state == S_NONE))
			state = S_SPACE;
		else if (state != S_SINGLE && state != S_DOUBLE)
			state = S_NONE;
	}
	return (state);
}

int	ft_strslen(char **strs)
{
	int	i;

	i = 0;
	while (strs[i])
		i++;
	return (i);
}

int	is_redir(char *line)
{
	if (!ft_strncmp(line, "<<", ft_strlen(line)))
		return (1);
	if (!ft_strncmp(line, ">>", ft_strlen(line)))
		return (1);
	if (!ft_strncmp(line, ">", ft_strlen(line)))
		return (1);
	if (!ft_strncmp(line, "<", ft_strlen(line)))
		return (1);
	return (0);
}



// var_name = get_word(&line[ij[0] + 1]);
// if (!var_name)
// 	return (-1);
// var = getenv(var_name);
// ij[0] += ft_strlen(var_name);
// free(var_name);
// if (var)
// 	ft_strlcpy(&arg->str[ij[1]], var, ft_strlen(var) + 1);

// int	validate_command(t_command *command)
// {
// 	int	i;
//
// 	i = -1;
// 	while (command->args[++i].str)
// 	{
// 		if (command->args[i].is_redir && (!command->args[i + 1].str || command->args[i + 1].is_redir))
// 		{
// 			return (0);
// 		}
// 	}
// 	return (1);
// }

int	parse_command(char *str, t_command *command, t_minishell *shell)
{
	char	**args;
	char	**split;
	char	*cmd_path;

	split = split_spaces(str); // enleve spaces de la str 
	args = get_redirs(split, command);
	if (!args)
		return (free_strs(split), 0);
	//todo expand
	unquote_args(args);
	command->args = args;
	return (1);
}

int	parse_line(char *line, t_minishell *shell)
{
	char	**split_pipes;
	int		i;

	split_pipes = split_line_pipes(line); // separe selon le nb de pipes 
	if (!split_pipes) 
		return (-1);
	shell->command_count = ft_strslen(split_pipes); // compte le nb de pipes 
	shell->commands = ft_calloc(shell->command_count, sizeof(t_command)); // alloue un tableau de t_commands 
	if (!shell->commands) 
		return (-1);
	i = -1;
	while (++i < shell->command_count)
	{
		if (!parse_command(split_pipes[i], &shell->commands[i], shell))
		{
			ft_putstr_fd("parsing error\n", 2);
			return (free_strs(split_pipes), 0);
		}
	}
	return (1);
}
