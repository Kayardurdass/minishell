/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_built_in.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 17:12:49 by nsaid             #+#    #+#             */
/*   Updated: 2025/06/13 16:49:09 by nsaid            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

//#include "minishell.h"
#include "stdlib.h"
#include "stdio.h"
#include "unistd.h"
#include "string.h"


typedef struct s_args
{
	char *cmd;
	char *option;
	char *arg;
	int	i_cmd;
} t_args;

typedef struct s_env
{
	void *var;
	struct s_env *next;
} t_env;

typedef struct s_minishell
{
	char		**env;
	char		*pwd;
	int			*fds;
	int			fd_count;
	int			*pids;
	int			command_count;
}	t_minishell;

void	free_t_stack(t_env **list)
{
	t_env	*tempo;

	if (!*list)
	{
		return ;
	}
	while (*list != NULL)
	{
		tempo = (*list)->next;
		free(*list);
		*list = tempo;
	}
}

size_t	ft_strlen(const char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		i++;
	}
	return (i);
}
t_env	*ft_create_elem(void *data)
{
	t_env	*node;
	
	node = malloc(sizeof(t_env));
	if (!node)
		return (NULL);
	node->var = data;
	node->next = NULL;
	return (node);
}

void	ft_list_push_last(t_env **list, char *data)
{
	t_env	*node;
	t_env	*ptr_list;

	ptr_list = *list;
	node = ft_create_elem(data);
	if (!node)
	{
		free_t_stack(list);
		return ;
	}
	if (!ptr_list)
	{
		*list = node;
		return ;
	}
	while (ptr_list)
	{
		if (ptr_list->next == NULL)
		{
			ptr_list->next = node;
			return ;
		}
		ptr_list = ptr_list->next;
	}
}

int	is_build_in(char *cmd, char *option)
{
	t_args	command;

	if (strncmp(cmd, "echo", 10) == 0 && strncmp(option, "-n", 10) == 0)
		return (command.i_cmd = 1);
	if (strncmp(cmd, "cd", 10) == 0)
		return (command.i_cmd = 2);
	if (strncmp(cmd, "pwd", 10) == 0 && option == NULL)
		return (command.i_cmd = 3);
	if (strncmp(cmd, "export", 10) == 0 && option == NULL)
		return (command.i_cmd = 4);
	if (strncmp(cmd, "unset", 10) == 0 && option == NULL)
		return (command.i_cmd = 5);
	if (strncmp(cmd, "env", 10) == 0 && option == NULL)
		return (command.i_cmd = 6);
	if (strncmp(cmd, "exit", 10) == 0 && option == NULL)
		return (command.i_cmd = 7);
	return (0);
}

void	handle_cd(t_args *args)
{
	int	is_succes;

	is_succes = 0;
	if (args->arg == NULL)
	{
		printf("Invalid Path");
		return ;
	}

	is_succes = chdir(args->arg);


	if (is_succes == -1)
	{
		printf("Invalid Path");
	}
	if (is_succes == 0)
	{
		printf("MOVED");
	}
	
}

void	handle_pwd(void)
{
	char	buffer[8000000];
	
	buffer[0] = '\0';

	// cases like pwd lol pwd: too many arguments

	if(getcwd(buffer, 0) == NULL)
	{
		printf("Invalid");
	}
	else
		printf("%s", buffer);
}

size_t	ft_strlcat(char *dest, const char *src, size_t size)
{
	size_t	i;
	size_t	j;
	size_t	dest_len;
	size_t	src_len;

	i = 0;
	j = 0;
	dest_len = 0;
	src_len = ft_strlen((char *)src);
	while (dest[i] != '\0' && i < size)
	{
		i++;
	}
	dest_len = i;
	if (dest_len < size)
	{
		while (src[j] != '\0' && (dest_len + j) < size - 1)
		{
			dest[dest_len + j] = src[j];
			j++;
		}
		dest[dest_len + j] = '\0';
	}
	return (dest_len + src_len);
}
void	*ft_memset(void *s, int c, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		*(char *)(s + i) = (unsigned char)c;
		i++;
	}
	return (s);
}


void	handle_env(t_minishell *minishell)
{
	t_env	**stack;
	char	value[80000000];
	char	var_and_value[80000000];
	int	i;
	int	y;
	stack = malloc(sizeof(t_env));
	// cases option or arg

	i = 0;
	while (minishell->env[i])
	{
		y = 0;
		while (minishell->env[i][y])
		{
			value[y] = minishell->env[i][y];
			y++;
		}
		var_and_value[0] = *minishell->env[i];
		var_and_value[1] = value[y];
		i++;
		ft_list_push_last(stack, var_and_value);
		ft_memset(value, '\0', 800000);
	}
	
}

void    handle_built_in(t_args *args, t_minishell *minishell)
{
	handle_cd(args);
	handle_pwd();
	handle_env(minishell);
}

int main(int argc, char *argv[])
{
	(void)argc;

	t_args *args;
	t_minishell *minishell;

	args = malloc(sizeof(t_args));

	minishell = malloc(sizeof(t_minishell));

	
	minishell->env[0][0] = 'b';
	minishell->env[0][0] = 'l';

	args->cmd = argv[1];
	args->option = argv[2];
	args->arg = argv[3];
	
    handle_built_in(args, minishell);
}
