/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:06:51 by uanglade          #+#    #+#             */
/*   Updated: 2025/06/21 17:22:58 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_path_var(char **env, char *var)
{
	char	*ret;
	char	*tmp;
	int		i;
	int		len;

	if (!env)
		return (NULL);
	tmp = ft_strjoin(var, "=");
	if (!tmp)
		return (NULL);
	len = ft_strlen(tmp);
	i = -1;
	while (env[++i])
	{
		if (ft_strnstr(env[i], tmp, len))
			break ;
	}
	free(tmp);
	if (!env[i])
		return (NULL);
	return (&env[i][len]);
}

char	*get_cmd_path(char *cmd, char **env)
{
	char	*path;
	char	*temp;
	char	**cmd_paths;
	char	*tmp;
	int		i;

	if (ft_strchr(cmd, '/'))
	{
		if (!access(cmd, X_OK))
			return (ft_strdup(cmd));
		else
			return (NULL);
	}
	i = -1;
	tmp = get_path_var(env, "PATH");
	if (!tmp)
		return (NULL);
	cmd_paths = ft_split(tmp, ':');
	free(tmp);
	if (!cmd_paths)
		return (NULL);
	while (cmd_paths && cmd_paths[++i])
	{
		temp = ft_strjoin(cmd_paths[i], "/");
		path = ft_strjoin(temp, cmd);
		free(temp);
		if (path && !access(path, X_OK))
			return (free_strs(cmd_paths), path);
		free(path);
	}
	return (free_strs(cmd_paths), NULL);
}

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

int	count_split_pipes(char *line)
{
	t_state	state;
	int		i;
	int		count;

	state = S_NONE;
	i = -1;
	count = 1;
	while (line[++i])
	{
		state = get_state(line, &line[i]);
		if ((state == S_SPACE || state == S_NONE) && line[i] == '|')
		{
			line[i] = 0;
			count++;
		}
	}
	return (count);
}

char	**split_line_pipes(char *line)
{
	int		count;
	char	**split;
	int		i;
	int		j;
	t_state	state;

	count = count_split_pipes(line);
	printf("Split count: %d\n", count);
	split = ft_calloc(count + 1, sizeof(char*));
	if (!split)
		return (NULL);
	j = -1;
	i = 0;
	while (++j < count)
	{
		split[j] = ft_strtrim(&line[i], " ");
		if (!split[j])
			return (free_strs(split), NULL);
		i += ft_strlen(&line[i]) + 1;
	}
	return (split);
}

int	count_split_spaces(char *line)
{
	int		count;
	int		i;
	t_state	state;

	i = 0;
	state = S_NONE;
	count = 1;
	while (line[i] && get_state(line, &line[i]) == S_SPACE)
		line[i++] = 0;
	while (line[++i])
	{
		state = get_state(line, &line[i]);
		if (state == S_SPACE)
		{
			count++;
			while (line[i] && get_state(line, &line[i]) == S_SPACE)
				line[i++] = 0;
		}
	}
	printf("COUNT: %d\n", count);
	return (count);
}

char	**remove_spaces(char *line)
{
	int		len;
	char	**split;
	int		i;
	int		j;
	int		count;

	len = ft_strlen(line);
	count = count_split_spaces(line);
	split = ft_calloc(count + 1, sizeof(char*));
	if (!split)
		return (NULL);
	i = 0;
	j = -1;
	while (line[i] == 0 && i < len)
		i++;
	while (++j < count)
	{
		split[j] = ft_strdup(&line[i]);
		if (!split[j])
			return (free_strs(split), NULL);
		i += ft_strlen(split[j]);
		while (line[i] == 0 && i < len)
			i++;
	}
	return (split);
}

int	count_redir_count(char *line)
{
	int		i;
	int		j;
	int		count;
	t_state	state;

	i = -1;
	count = 0;
	while (line[++i])
	{
		state = get_state(line, &line[i]);
		if ((state == S_NONE || state == S_SPACE) && line[i] == '>' && line[i] == '>')
		{
			count++;
			i++;
		}
		else if ((state == S_NONE || state == S_SPACE) && line[i] == '<' && line[i] == '<')
		{
			count++;
			i++;
		}
		else if ((state == S_NONE || state == S_SPACE) && line[i] == '<' && line[i] != '<')
			count++;
		else if ((state == S_NONE || state == S_SPACE) && line[i] == '>' && line[i] != '>')
			count++;
	}
	return (count);
}

int	count_tokens(char *str)
{
	t_state	state;
	int		count;
	int		i;
	int		in_token;

	i = 0;
	count = 0;
	in_token = 0;
	while (str[i])
	{
		state = get_state(str, &str[i]);
		if (state == S_NONE && isspace(str[i]))
		{
			if (in_token)
				count++, in_token = 0;
			i++;
			continue;
		}
		if (state == S_NONE && (str[i] == '>' || str[i] == '<'))
		{
			if (in_token)
				count++, in_token = 0;
			if (str[i + 1] == str[i])
				count++, i += 2;
			else
				count++, i++;
			continue;
		}
		in_token = 1;
		i++;
	}
	if (in_token)
		count++;
	return (count);
}

int	fill_tokens(char *str, char **tokens)
{
	t_state	state;
	int		i;
	int		start;
	int		token_idx;

	i = 0;
	start = 0;
	token_idx = 0;
	while (str[i])
	{
		state = get_state(str, &str[i]);

		if (state == S_NONE && isspace(str[i]))
		{
			if (start < i)
				tokens[token_idx++] = ft_strndup(str + start, i++ - start);
			if (!tokens[token_idx - 1])
				return (0);
			while (ft_isspace(str[i]))
				i++;
			start = i;
			continue;
		}
		if (state == S_NONE && (str[i] == '>' || str[i] == '<'))
		{
			if (start < i)
			{
				tokens[token_idx++] = ft_strndup(str + start, i - start);
				if (!tokens[token_idx - 1])
					return (0);
			}
			if (str[i + 1] == str[i])
			{
				tokens[token_idx++] = ft_strndup(str + i, 2);
				if (!tokens[token_idx - 1])
					return (0);
				i += 2;
			}
			else
			{
				tokens[token_idx++] = ft_strndup(str + i++, 1);
				if (!tokens[token_idx - 1])
					return (0);
			}
			start = i;
			continue;
		}
		i++;
	}
	if (start < i)
		tokens[token_idx++] = ft_strndup(str + start, i - start);
	if (!tokens[token_idx - 1])
		return (0);
	tokens[token_idx] = NULL;
	return (1);
}

char	**split_redirections_line(char *str)
{
	int token_count;
	char **tokens;

	token_count = count_tokens(str);
	tokens = malloc(sizeof(char *) * (token_count + 1));
	if (!tokens)
		return (NULL);
	if (!fill_tokens(str, tokens))
		return (free_strs(tokens), NULL);
	return (tokens);
}

char	**split_redirections(char **input)
{
	int		i;
	int		j;
	char	**final;
	int		k;
	char	**split;

	i = -1;
	j = 0;
	j = 0;
	final = NULL;
	while (input[++i])
		j += count_tokens(input[i]);
	final = ft_calloc(j + 1, sizeof(char *));
	if (!final)
		return (NULL);
	k = 0;
	i = -1;
	while (input[++i])
	{
		split = split_redirections_line(input[i]);
		if (!split)
			return (NULL);
		j = -1;
		while (split[++j])
			final[k++] = split[j];
		free(split);
	}
	return final;
}

int	is_redir(char *line)
{
	if (!ft_strncmp(line, "<<", 2))
		return (1);
	if (!ft_strncmp(line, ">>", 2))
		return (1);
	if (!ft_strncmp(line, ">", 1))
		return (1);
	if (!ft_strncmp(line, "<", 1))
		return (1);
	return (0);
}

int	word_length(char *str)
{
	int	len;
	int	i;

	i = -1;
	len = 0;
	while (str[++i])
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			break ;
		len++;
	}
	return (len);
}

char	*get_word(char *str)
{
	int		word_len;
	char	*word;

	word_len = word_length(str);
	word = ft_strndup(str, word_len);
	return (word);
}

int	count_double_length(char *line, int *i, char **env)
{
	int		len;
	char	*var_name;
	char	*var;
	
	len = 0;
	while (line[++(*i)] != '\"' && line[*i])
	{
		if (line[*i] == '$')
		{
			var_name = get_word(&line[*i + 1]);
			if (!var_name)
				return (-1);
			var = get_path_var(env, var_name);
			*i += ft_strlen(var_name);
			free(var_name);
			if (var)
				len += ft_strlen(var);
		}
		else
			len++;
	}
	return (len);
}

int	get_unquoted_length(char *line, char **env)
{
	int		i;
	int		len;
	t_state	state;
	char	*var_name;
	char	*var;

	i = -1;
	len = 0;
	while (line[++i])
	{
		state = get_state(line, &line[i]);
		if (state == S_NONE)
		{
			if (line[i] == '$')
			{
				var_name = get_word(&line[i + 1]);
				if (!var_name)
					return (-1);
				var = get_path_var(env, var_name);
				i += ft_strlen(var_name);
				free(var_name);
				if (var)
					len += ft_strlen(var);
			}
			else
				len++;
		}
		if (state == S_DOUBLE)
		{
			len += count_double_length(line, &i, env);
		}
		if (state == S_SINGLE)
		{
			while (line[++i] != '\'' && line[i])
				len++;
		}
	}
	return (len);
}

int	get_double_quotes(char *line, int *ij, char **env, char *arg)
{
	char	*var_name;
	char	*var;
	int		i;
	
	while (line[++ij[0]] != '\"' && line[ij[0]])
	{
		if (line[ij[0]] == '$')
		{
			var_name = get_word(&line[ij[0] + 1]);
			if (!var_name)
				return (1);
			var = get_path_var(env, var_name);
			ij[0] += ft_strlen(var_name);
			free(var_name);
			if (var)
			{
				i = -1;
				while (var[++i])
					arg[ij[1]++] = var[i];
			}
		}
		else
			arg[ij[1]++] = line[ij[0]];
	}
	return (0);
}

int	parse_quotes(char *line, t_arg *arg, t_minishell *minishell)
{
	int		ij[2];
	int		len;
	t_state	state;
	char	*var_name;
	char	*var;

	if (is_redir(line))
	{
		arg->is_redir = 1;
		arg->str = ft_strdup(line);
		if (!arg->str)
			return (0);
		return (1);
	}
	len = get_unquoted_length(line, minishell->env);
	if (len == -1)
		return (0);
	printf("\tLength: %d\n", len);
	arg->str = ft_calloc(len + 1, sizeof(char));
	ij[0] = -1;
	ij[1] = 0;
	while (line[++ij[0]])
	{
		state = get_state(line, &line[ij[0]]);
		if (state == S_NONE)
		{
			if (line[ij[0]] == '$')
			{
				var_name = get_word(&line[ij[0] + 1]);
				if (!var_name)
					return (-1);
				var = get_path_var(minishell->env, var_name);
				ij[0] += ft_strlen(var_name);
				free(var_name);
				if (var)
					ft_strlcpy(&arg->str[ij[1]], var, ft_strlen(var) + 1);
			}
			else
				arg->str[ij[1]++] = line[ij[0]];
		}
		if (state == S_DOUBLE)
		{
			get_double_quotes(line, ij, minishell->env, arg->str);
		}
		if (state == S_SINGLE)
		{
			while (line[++ij[0]] != '\'' && line[ij[0]])
				arg->str[ij[1]++] = line[ij[0]];
		}
	}
	return (1);
}

int	strslen(char **strs)
{
	int	i;

	i = 0;
	while (strs[i])
		i++;
	return (i);
}

int	parse_line(char *line, t_minishell *shell)
{
	char	**pipes_split;
	char	**space_split;
	char	**redir_split;
	int		i;
	int		j;

	pipes_split = split_line_pipes(line);
	if (!pipes_split)
		return (0);
	shell->commands = ft_calloc(strslen(pipes_split), sizeof(t_command));
	if (!shell->commands)
		return (free_strs(pipes_split), 0);
	i = -1;
	while (pipes_split[++i])
	{
		printf("split pipes: %s\n", pipes_split[i]);
		j = -1;
		space_split = remove_spaces(pipes_split[i]);
		if (!space_split)
			return (free_strs(pipes_split), 0);
		redir_split = split_redirections(space_split);
		free_strs(space_split);
		if (!redir_split)
			return (0);
		shell->commands[i].args = ft_calloc(strslen(redir_split), sizeof(t_arg));
		if (!shell->commands[i].args)
			return (0);
		while (redir_split[++j])
		{
			if (!parse_quotes(redir_split[j], &shell->commands[i].args[j], shell))
				return (0);
			printf("\targument: %s\n", shell->commands[i].args[j].str);
		}
		free_strs(redir_split);
	}
	free_strs(pipes_split);
	return (1);
}

