/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:06:51 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/12 21:39:51 by uanglade         ###   ########.fr       */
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

int	parse_command(char *str, t_command *command, t_minishell *shell)
{
	char	**args;
	char	**split;
	char	*cmd_path;

	split = split_spaces(str);
	if (!split)
		return (0);
	args = get_redirs(split, command);
	if (!args)
		return (free_strs(split), 0);
	if (!unquote_args(args))
		return (free_strs(args), free_strs(split), 0);
	command->args = args;
	free_strs(split);
	return (1);
}

int	parse_line(char *line, t_minishell *shell)
{
	char	**split_pipes;
	int		i;

	split_pipes = split_line_pipes(line);
	if (!split_pipes)
		return (0);
	shell->command_count = ft_strslen(split_pipes);
	shell->commands = ft_calloc(shell->command_count, sizeof(t_command));
	if (!shell->commands)
		return (free_strs(split_pipes), 0);
	i = -1;
	while (++i < shell->command_count)
	{
		if (!parse_command(split_pipes[i], &shell->commands[i], shell))
		{
			ft_putstr_fd("parsing error\n", 2);
			return (free_strs(split_pipes), free(shell->commands), 0);
		}
	}
	free_strs(split_pipes);
	return (1);
}
