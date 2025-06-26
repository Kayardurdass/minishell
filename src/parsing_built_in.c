/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_built_in.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 17:12:49 by nsaid             #+#    #+#             */
/*   Updated: 2025/06/26 02:50:08 by uanglade         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	create_env(t_minishell *minishell)
{
	int	i;

	i = 0;
	minishell->bt_env = ft_lstnew(minishell->env[0]);
	while (minishell->env[++i])
	{
		ft_lstadd_back(&minishell->bt_env, ft_lstnew(minishell->env[i]));
	}
}

char	**update_env(t_minishell *minishell)
{
	t_list	*current;
	char	**env;
	int		len;
	int		i;
	
	current = minishell->bt_env;
	len = ft_lstsize(current);
	env = ft_calloc(len + 1, sizeof(char*));
	if (!env)
		return (NULL);
	i = -1;
	while (++i < len)
	{
		env[i] = ft_strdup((char*)current->content);
		if (!env[i])
			return (free_strs(env), NULL);
		current = current->next;
	}
	return (env);
}

int		is_echo_n(t_command *command, t_arg *args)
{
	int		i;
	int		y;
	if (!args[2].str) 
	{
		return -1;
	}
	i = 2;
	y = 0;
	while (args[i].str) 
	{
		if (args[i].str[0] != '-' && args[i].str[1] != 'n' || args[i].str[1] != 'e' || args[i].str[1] != 'E') 
			return (-1);
		y = 1;
		while (args[i].str[y] == 'n' || args[i].str[y] == 'e' || args[i].str[y] == 'E') 
		{
			if (args[i].str[y] != 'n' || args[i].str[y] != 'e' || args[i].str[y] != 'E') 
				return (-1);
			y++;	
		}
		command->i_cmd_count = i + 1;
		i++;
	}
	return (1);
}

//
// int		is_cd(t_command *command, t_args *args)
// {
// 	int		i;
//
// 	i = 0;
// 	while()
// 	{
//
// 	}
// }

void	handle_echo(t_command *command, t_arg args)
{

}

 int	is_build_in(t_minishell *minishell)
 {
 	t_arg	*args;
	t_command	*command;

 	args =	minishell->commands->args;
	command = minishell->commands;
 	if (strncmp(args[0].str, "echo", 5) == 0)
 		return (command->i_cmd = is_echo_n(command, minishell->commands->args));
 	if (strncmp(args[0].str, "cd", 3) == 0)
 		return (command->i_cmd = 2);
 	// if (strncmp(args[0].str, "pwd", 4) == 0)
 	// 	return (command.i_cmd = 3);
 	// if (strncmp(args[0].str, "export", 7) == 0)
 	// 	return (command.i_cmd = 4);
 	// if (strncmp(args[0].str, "unset", 6) == 0)
 	// 	return (command.i_cmd = 5);
 	// if (strncmp(args[0].str, "env", 4) == 0)
 	// 	return (command.i_cmd = 6);
 	// if (strncmp(args[0].str, "exit", 5) == 0)
 	// 	return (command.i_cmd = 7);
 	return (0);
 }

void	handle_cd(t_minishell *minishell)
{
	int	is_succes;

	is_succes = chdir(minishell->commands->args[1].str);

	if (is_succes == -1)
	{
		printf("Invalid Path");
		return;
	}
}


void	handle_unset(t_minishell *minishell, t_command *command)
{
	int	i;
	t_list	*current;
	t_list *prev;
	t_list	*next;
	i = 0;
	
	if (!minishell->bt_env || !command->args) {
		return ;
	}

	current = minishell->bt_env;
	prev = NULL;
	next = NULL;
	while (current->next)
	{
		if (ft_strncmp((char *)current->content, command->args[1].str, 4) == 0) 
		{
			next = current->next;
			free(current);
			prev->next = next;
			return ;
		}
		prev = current;
		current = current->next;
	}
}

void	handle_pwd(void)
{
	char	*pwd;

	pwd = getenv("PWD");
	if(pwd == NULL)
		printf("Could not get pwd");
	else
		printf("%s", pwd);
}

void	handle_env(t_minishell *minishell)
{
	int	i;

	i = 0;
	while (minishell->env[i])
	{
		printf("%s", minishell->env[i]);
		printf("\n");
		i++;
	}
}

void	handle_export(t_minishell *minishell, t_command *command)
{
	ft_lstadd_back(&minishell->bt_env, ft_lstnew(command->args[1].str));
}

static void	print(void *str)
{
	printf("env: %s\n", (char*)str);
}



void    handle_built_in(t_minishell *minishell)
{
	if (is_build_in(minishell) == 0) 
	{
		return;
	}
	// create_env(minishell);
	//
	if (minishell->commands->i_cmd == 2) {
		handle_cd(minishell);	
	}
	// // handle_pwd();
	// handle_env(minishell);
	// handle_unset(minishell, minishell->commands);
	// printf("\n\n\n\n");
	// // ft_lstiter(minishell->bt_env, print);
	// minishell->env = update_env(minishell);
	// handle_env(minishell);
	// handle_export(minishell, minishell->commands);
	//handle_exit(minishell);
}


//
// void	get_parsing_built_in(t_minishell *minishell)
// {
// 	char	*cmd;
// 	int		i;
//
// 	i = 0;
// 	while(minishell->args->str[i])
// 	{
// 		if(minishell->args->is_redir == 1)
// 		{
// 			i++;
// 			continue;
// 		}
// 		if (minishell->args->str[i]) {
//
// 		}
// 	}
// }


