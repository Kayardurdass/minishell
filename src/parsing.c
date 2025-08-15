/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:06:51 by uanglade          #+#    #+#             */
/*   Updated: 2025/08/15 23:28:32 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_state	get_state(char *line, char *address)
{
	int		i;
	t_state	state;

	if (*address == '\0')
		return (S_ERROR);
	state = S_TEXT;
	i = -1;
	while (&line[++i] != address + 1)
	{
		if (line[i] == '\"' && state == S_DOUBLE)
			state = S_TEXT;
		else if (line[i] == '\"' && state == S_TEXT)
			state = S_DOUBLE;
		if (line[i] == '\'' && state == S_SINGLE)
			state = S_TEXT;
		else if (line[i] == '\'' && state == S_TEXT)
			state = S_SINGLE;
		if (state != S_SINGLE && state != S_DOUBLE)
			state = S_TEXT;
	}
	return (state);
}

int	nb_commands(t_token_l *tokens)
{
	int	i;
	int	count;

	i = -1;
	count = 1;
	while (++i < tokens->count)
	{
		if (tokens->tokens[i].type == T_PIPE)
			count++;
	}
	return (count);
}

int	get_redir_type(char *str)
{
	if (str[0] == '>')
		return (T_OUTPUT);
	if (str[0] == '<')
		return (T_INPUT);
	if (str[0] == '<' && str[1] == '<')
		return (T_HEREDOC);
	if (str[0] == '>' && str[1] == '>')
		return (T_APPEND);
	return (0);
}

int	collect_redirections(t_token_l *tokens, t_command *command)
{
	int	i;
	int	count;
	int	j;

	i = -1;
	count = 0;
	while (++i < tokens->count && tokens->tokens[i].type != T_PIPE)
	{
		if (tokens->tokens[i].type == T_REDIR)
			count++;
	}
	command->nb_redirs = count;
	command->redirs = ft_calloc(count, sizeof(t_redir));
	if (!command->redirs)
		return (0);
	j = 0;
	while (++i < tokens->count && tokens->tokens[i].type != T_PIPE)
	{
		if (tokens->tokens[i].type == T_REDIR)
		{
			command->redirs[j++] = (t_redir){get_redir_type(tokens->tokens[i].value), tokens->tokens[i + 1].value};
		}
	}
	return (1);
}

int	collect_args(t_token_l *tokens, t_command *command)
{
	int	i;
	int	count;
	int	j;

	i = -1;
	count = 0;
	while (++i < tokens->count && tokens->tokens[i].type != T_PIPE)
	{
		if (tokens->tokens[i].type == T_REDIR)
		{
			i++;
		}
		else
			count++;
	}
	command->nb_args = count;
	command->args = ft_calloc(count, sizeof(char *));
	if (!command->args)
		return (0);
	i = -1;
	j = 0;
	while (++i < tokens->count && tokens->tokens[i].type != T_PIPE)
	{
		if (tokens->tokens[i].type == T_REDIR)
		{
			i++;
		}
		else
		{
			command->args[j++] = tokens->tokens[i].value;
		}
	}
	return (1);
}

int	next_pipe(t_token_l *tokens, int index)
{
	while (index < tokens->count)
	{
		if (tokens->tokens[index].type == T_PIPE)
			return (index + 1);
		index++;
	}
	return (-1);
}

int	to_commands(t_parser *parser, t_minishell *shell)
{
	int			i;
	int			j;
	t_token_l	tmp;

	i = -1;
	shell->command_count = nb_commands(&parser->concat);
	shell->commands = ft_calloc(shell->command_count, sizeof(t_command));
	if (!shell->commands)
		return (0);
	j = 0;
	tmp = parser->concat;
	while (++i < shell->command_count)
	{
		collect_redirections(&tmp, &shell->commands[i]);
		collect_args(&tmp, &shell->commands[i]);
		printf("Redirs: %d, Args: %d\n", shell->commands[i].nb_redirs, shell->commands[i].nb_args);
		j = next_pipe(&tmp, j);
		tmp.tokens += j;
		tmp.count -= j;
	}
	return (1);
}

int	parse_line(char *line, t_minishell *shell)
{
	t_parser	parser;

	parser = (t_parser){0};
	parser.start = line;
	parser.env = shell->bt_env;
	if (!tokenize(&parser))
		return (free_tokens(&parser.tokenized), 0);
	if (!analize_tokens(&parser.tokenized))
		return (free_tokens(&parser.tokenized), 0);
	if (!expand(&parser))
		return (free_tokens(&parser.tokenized), 0);
	if (!retokenize(&parser))
		return (free_tokens(&parser.tokenized), 0);
	if (!concat_tokens(&parser))
		return (free_tokens(&parser.concat), free_tokens(&parser.tokenized), 0);
	print_tokens(&parser.concat);
	to_commands(&parser, shell);
	return (1);
}
