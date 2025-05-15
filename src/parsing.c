/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:06:51 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/15 23:52:51 by nsaid            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**get_path(char **env)
{
	char	**ret;
	int		i;

	i = -1;
	while (env[++i])
	{
		if (ft_strnstr(env[i], "PATH=", ft_strlen("PATH=")))
			break ;
	}
	if (!env[i])
		return (NULL);
	ret = ft_split(env[i] + ft_strlen("PATH="), ':');
	return (ret);
}

char	*get_cmd_path(char *cmd, char **env)
{
	char	*path;
	char	*temp;
	char	**cmd_paths;
	int		i;

	if (ft_strchr(cmd, '/'))
	{
		if (!access(cmd, X_OK))
			return (ft_strdup(cmd));
		else
			return (NULL);
	}
	i = -1;
	cmd_paths = get_path(env);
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

void	handle_option_arg(t_command **command)
{
}

int	is_build_in(char *cmd, char *option, char *argument)
{
	t_command	command;

	command.i_cmd = 0;
	if (ft_strncmp(cmd, "echo", 10) == 0 && ft_strncmp(option, "-n", 10) == 0)
		return (command.i_cmd = 1);
	if (ft_strncmp(cmd, "cd", 10) == 0 && option)
		return (command.i_cmd = 2);
	if (ft_strncmp(cmd, "pwd", 10) == 0 && option == NULL)
		return (command.i_cmd = 3);
	if (ft_strncmp(cmd, "export", 10) == 0 && option == NULL)
		return (command.i_cmd = 4);
	if (ft_strncmp(cmd, "unset", 10) == 0 && option == NULL)
		return (command.i_cmd = 5);
	if (ft_strncmp(cmd, "env", 10) == 0 && option == NULL)
		return (command.i_cmd = 6);
	if (ft_strncmp(cmd, "exit", 10) == 0 && option == NULL)
		return (command.i_cmd = 7);
	return (0);
}

void	reset_command_count(t_parse_state **state, char c)
{
	// echo '' == reset
	if (c == '\'' && (*state)->is_in_simple_quotes)
	{
		**state = (t_parse_state){0};
	}
	// echo "" == reset
	else if (c == '\"' && (*state)->is_in_double_quotes)
	{
		**state = (t_parse_state){0};
	}
	// echo    f = reset
	// else if (c = ft_isprint(c) && (*state)->is_in_space)
	// {
	// 	**state = (t_parse_state){0};
	// }
	// // echo "  " = pass
	// else if (c == ' ' && (*state)->is_in_space)
	// {
	// 	return ;
	// }
}

void	init_command_count(t_parse_state **state, char c)
{
	// echo ' == init
	if (c == '\'' && !(*state)->is_in_double_quotes)
	{
		**state = (t_parse_state){0};
		(*state)->is_in_simple_quotes = 1;
	}
	// echo " = init
	else if (c == '\"' && !(*state)->is_in_double_quotes)
	{
		**state = (t_parse_state){0};
		(*state)->is_in_double_quotes = 1;
	}
	// echo space && no status = init
	else if (c == ' ' && !(*state)->is_in_space && !(*state)->is_in_double_quotes && !(*state)->is_in_simple_quotes)
	{
		**state = (t_parse_state){0};
		(*state)->is_in_space = 1;
	
	}
	// else if (c = ft_isprint(c) && (*state)->is_in_space)
	// {
	// 	**state = (t_parse_state){0};
	// }
}

void	utils_command_count(t_parse_state **state, char c)
{
	reset_command_count(state, c);
	init_command_count(state, c);
}

int	utils_command_count_2(t_parse_state **state, char c, char c_1, int *i)
{
	if (c == '|' && (*state)->is_in_space)
	{
		printf("| detected\n");
	}
	else if (c == '<' && c_1 == '<' && (*state)->is_in_space && (*i)++)
	{
		printf("<< detected\n");
	}
	else if (c == '<' && (*state)->is_in_space)
	{
		printf("< detected\n");
	}
	else if (c == '>' && c_1 == '>' && (*state)->is_in_space && (*i)++)
	{
		printf(">> detected\n");
	}
	else if (c == '>' && (*state)->is_in_space)
	{
		printf("> detected\n");
	}
	else
		return (0);
	return (1);
}

void	*alloc_struct(size_t size)
{
	void	*ptr;

	ptr = malloc(size);
	if (!ptr)
	{
		return (NULL);
	}

	ft_memset(ptr, '\0', size);
	
	return (ptr);
}

// void	free_struct()

int	get_command_count(const char *line)
{
	int				i;
	t_parse_state	*state;
	int				count;

	state = alloc_struct(sizeof(t_parse_state));
	i = -1;
	count = 0;
	while (line[++i])
	{
		utils_command_count(&state, line[i]);
		if (utils_command_count_2(&state, line[i], line[i + 1], &i) == 1 && count++)
			*state = (t_parse_state){0};
		printf("State: simple: %d double: %d space: %d\n",(*state).is_in_simple_quotes, (*state).is_in_double_quotes,(*state).is_in_space);
	}
	return (count);
}

t_command	*parse_line(const char *line, t_minishell *shell)
{
	t_command	*commands;
	char		**command_split;

	printf("nb commands: %d\n", get_command_count(line));
	// command_split = ft_split(line, ' ');
	// if ((is_build_in(command_split[0], command_split[1]) >= 1))
	// {
	// 	commands.path = handle_string(command_split[1]);
	// 	printf("Build-In: %s\n", commands.path);
	// }
	// else
	// {
	// 	commands.path = get_cmd_path(command_split[0], shell->env);
	// 	printf("Command path: %s\n", commands.path);
	// }
	return (commands);
}
