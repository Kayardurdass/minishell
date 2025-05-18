/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.line[*i]                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:06:51 by uanglade          #+#    #+#             */
/*   Updated: 2025/05/16 22:17:12 by nsaid            ###   ########.fr       */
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
void	set_state_zero(t_parse_state **state)
{
	(*state)->is_in_double_quotes = 0;
	(*state)->is_in_simple_quotes = 0;
	(*state)->is_in_space = 0;
	(*state)->is_in_word = 0;
}

// is_min = 1 (init), is_max = 2 (reset);
void	define_extract_condition(t_parse_state **state, int i, const char *line, int is_value)
{

	// init or reset;
	if ((*state)->max == 0 && (*state)->min == 0)
	{
		(*state)->max = -1;
		(*state)->min = -1;
	}
	
	// init case;
	if ((*state)->max && (*state)->min == -1)
	{
		(*state)->max = -1;
	}
	
	// avoid conflit;
	if (is_value == 2 && (*state)->min >= 0 && (*state)->max == -1)
	{
		(*state)->max = i;
	}
	else if (is_value == 1 && (*state)->min == -1 && (*state)->max == -1)
	{
		(*state)->min = i;
	}
	// extract
	printf("My_Line:%s\n", line);
	if ((*state)->min != -1 && (*state)->max != -1)
	{	
		printf("\n*Extracted(top)* :%s<- | min:%d max;%d\n\n", ft_substr(line, (*state)->min, (*state)->max - (*state)->min) , (*state)->min, (*state)->max);
		(*state)->max = -1;
		(*state)->min = -1;
	}
}

int	reset_command_count(t_parse_state **state, int *i, const char *line)
{
	printf("Character:%c<- nxt_character :%c<- index:%d<- length :%zu<-\n", line[*i], line[*i + 1], *i, ft_strlen(line));
	if (line[*i] == '\'' && (*state)->is_in_simple_quotes)
	{
		printf("->Reset 1\n");
	}
	// echo "" == reset 2
	else if (line[*i] == '\"' && (*state)->is_in_double_quotes && !(*state)->is_in_word)
	{
		printf("->Reset 2\n %c", line[*i]);
		define_extract_condition(state, *i - 1, line, 2);
	}
	else if (line[*i] != ' ' && (*state)->is_in_space)
	{
		printf("->Reset 3\n");
	}
	else if(line[*i] == ' ' && (*state)->is_in_word && !(*state)->is_in_space && !(*state)->is_in_double_quotes && !(*state)->is_in_simple_quotes)
	{
		printf("->Reset 4\n");
		define_extract_condition(state, *i, line, 2);
	}
	else if(*i == ft_strlen(line) - 1)
	{
		printf("->Reset 5\n");
		define_extract_condition(state, (*i) + 1, line, 2);
	}
	else
		return (0);
	set_state_zero(state);
	return (1);
	
	// echo    f = reset
	// else if (line[*i] = ft_isprint(c) && (*state)->is_in_space)
	// {
	// 	**state = (t_parse_state){0};
	// }
	// // echo "  " = pass
}

int	init_command_count(t_parse_state **state, int *i, const char *line)
{
	printf("Character:%c<- nxt_character :%c<- index:%d<- length :%zu<-\n", line[*i], line[*i + 1], *i, ft_strlen(line));
	// echo ' == init
	if (line[*i] == '\'' && !(*state)->is_in_double_quotes)
	{
		set_state_zero(state);
		printf("->Init 1\n");
		(*state)->is_in_simple_quotes = 1;
	}
	// echo " = init
	else if (line[*i] == '\"' && !(*state)->is_in_double_quotes)
	{
		printf("->Init 2\n");
		define_extract_condition(state, *i, line, 1);
		set_state_zero(state);
		(*state)->is_in_double_quotes = 1;
	}
	// echo space && no status = init
	else if (line[*i] == ' ' && !(*state)->is_in_space && !(*state)->is_in_double_quotes && !(*state)->is_in_simple_quotes)
	{
		set_state_zero(state);
		printf("->Init 3\n");
		(*state)->is_in_space = 1;
	}
	else if(ft_isprint(line[*i]) && !(*state)->is_in_word && !(*state)->is_in_space && !(*state)->is_in_double_quotes && !(*state)->is_in_simple_quotes)
	{
		set_state_zero(state);
		printf("->Init 4\n");
		define_extract_condition(state, *i, line, 1);
		(*state)->is_in_word = 1;
	}
	else
		return (0);
	return (1);
	// else if (line[*i] = ft_isprint(c) && (*state)->is_in_space)
	// {
	// 	**state = (t_parse_state){0};
	// }
}
// int	reset_two_command_count(t_parse_state **state, int *i, const char *line)
// {
// 	printf("Character:%c<- nxt_character :%c<- index:%d<- length :%zu<-\n", line[*i], line[*i + 1], *i, ft_strlen(line));
// 	if (line[*i] == ' ' && (*state)->is_in_word && !(*state)->is_in_space)
// 	{
// 		(*state)->is_in_word = 0;
// 		(*state)->is_in_space = 1;
// 	}
// 	else if (line[*i] == ' ' && (*state)->is_in_word && (*state)->is_in_space)
// 	{
// 		/
// 	}
	
// 	else
// 		return (0);
// 	return (1);
	
// 	// echo    f = reset
// 	// else if (line[*i] = ft_isprint(c) && (*state)->is_in_space)
// 	// {
// 	// 	**state = (t_parse_state){0};
// 	// }
// 	// // echo "  " = pass
// }

void	utils_command_count(t_parse_state **state, int *i, const char *line)
{
	if(reset_command_count(state, i, line) == 1)
	{
		printf("\nRESET:%c<-\n", line[*i]);
	}
	else if (init_command_count(state, i, line) == 1)
	{
		printf("\nINIT:%c<-\n", line[*i]);
	}
	else
		printf("\nPASS:%c<-\n", line[*i]);
	printf("==========================================\n\n\n");
}

int	utils_command_count_2(t_parse_state **state, const char *line, int *i)
{
	if (line[*i] == '|' && (*state)->is_in_space)
	{
		printf("| detected\n");
	}
	else if (line[*i] == '<' && line[*i + 1] == '<' && (*state)->is_in_space && (*i)++)
	{
		printf("<< detected\n");
	}
	else if (line[*i] == '<' && (*state)->is_in_space)
	{
		printf("< detected\n");
	}
	else if (line[*i] == '>' && line[*i + 1] == '>' && (*state)->is_in_space && (*i)++)
	{
		printf(">> detected\n");
	}
	else if (line[*i] == '>' && (*state)->is_in_space)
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
	if (!state)
		return (-1);
	state->length = ft_strlen(line);
	i = -1;
	count = 0;
	while (line[++i])
	{
		utils_command_count(&state, &i, line);
		if (utils_command_count_2(&state, line, &i) == 1 && count++)
			*state = (t_parse_state){0};
		printf("State: word:%d simple: %d double: %d space: %d To Extract: min: %d max: %d\n",(*state).is_in_word, (*state).is_in_simple_quotes, (*state).is_in_double_quotes,(*state).is_in_space, (*state).min, (*state).max);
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
