/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 17:12:49 by nsaid             #+#    #+#             */
/*   Updated: 2025/07/12 18:29:58 by uanglade         ###   ########.fr       */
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

int	set_env(char *key, char *value, t_list **env)
{
	t_list	*current;
	char	*final;
	t_list	*new;

	final = ft_calloc(ft_strlen(key) + ft_strlen(value) + 2, sizeof(char));
	if (!final)
		return (0);
	ft_strlcpy(final, key, ft_strlen(key) + ft_strlen(value) + 2);
	final[ft_strlen(key)] = '=';
	ft_strlcpy(&final[ft_strlen(key) + 1], value, ft_strlen(key) + ft_strlen(value) + 2);
	current = *env;
	while (current)
	{
		if (!ft_strncmp(current->content, key, ft_strchr(current->content, '=') - (char*)current->content))
		{
			current->content = final;
			return (1);
		}
		current = current->next;
	}
	new = ft_lstnew(final);
	ft_lstadd_back(env, new);
	return (1);
}

char	*get_env(char *key, t_list *env)
{
	t_list	*current;

	current = env;
	while (current)
	{
		if (!ft_strncmp(current->content, key, ft_strchr(current->content, '=') - (char*)current->content))
		{
			return (ft_strchr(current->content, '=') + 1);
		}
		current = current->next;
	}
	return (NULL);
}

// int		is_echo_n(t_command *command, t_arg *args)
// {
// 	int		i;
// 	int		y;
// 	if (!args[1].str)
// 	{
// 		return -1;
// 	}
// 	i = 1;
// 	y = 0;
// 	command->i_cmd_count = 1;
// 	while (args[i].str)
// 	{
// 		y = 0;
// 		if (args[i].str[0] == '-')
// 		{
// 			command->i_cmd_count = i;
// 		}
// 		else {
// 			return (1);
// 		}
// 		y++;
// 		while (args[i].str[y] == 'n' || args[i].str[y] == 'e' || args[i].str[y] == 'E')
// 		{
// 			if (args[i].str[y] != 'n' && args[i].str[y] != 'e' && args[i].str[y] != 'E')
// 				return (1);
// 			y++;
// 		}
// 		i++;
// 	}
// 	printf("hereend??\n\n");
// 	return (1);
// }
//
// //
// // int		is_cd(t_command *command, t_args *args)
// // {
// // 	int		i;
// //
// // 	i = 0;
// // 	while()
// // 	{
// //
// // 	}
// // }
//
// void	handle_echo(t_command *command, t_arg *args)
// {
// 	printf("here\n\n");
// 	printf("Bt_echo ->:%s\n", command->args[1].str + command->i_cmd_count);
// }
//
//  int	is_build_in(t_minishell *minishell)
//  {
//  	t_arg	*args;
// 	t_command	*command;
//
//  	args = minishell->commands->args;
// 	command = minishell->commands;
//  	if (strncmp(args[0].str, "echo", 5) == 0)
// 	{
// 		printf("here\n\n");
//  		return (command->i_cmd = is_echo_n(command, minishell->commands->args));
// 	}
//  	if (strncmp(args[0].str, "cd", 3) == 0)
//  		return (command->i_cmd = 2);
//  	// if (strncmp(args[0].str, "pwd", 4) == 0)
//  	// 	return (command.i_cmd = 3);
//  	// if (strncmp(args[0].str, "export", 7) == 0)
//  	// 	return (command.i_cmd = 4);
//  	// if (strncmp(args[0].str, "unset", 6) == 0)
//  	// 	return (command.i_cmd = 5);
//  	// if (strncmp(args[0].str, "env", 4) == 0)
//  	// 	return (command.i_cmd = 6);
//  	// if (strncmp(args[0].str, "exit", 5) == 0)
//  	// 	return (command.i_cmd = 7);
//  	return (0);
//  }
//
// void	handle_cd(t_minishell *minishell)
// {
// 	int	is_succes;
//
// 	is_succes = chdir(minishell->commands->args[1].str);
//
// 	if (is_succes == -1)
// 	{
// 		printf("Invalid Path");
// 		return;
// 	}
// }
//
//
// void	handle_unset(t_minishell *minishell, t_command *command)
// {
// 	int	i;
// 	t_list	*current;
// 	t_list *prev;
// 	t_list	*next;
// 	i = 0;
//
// 	if (!minishell->bt_env || !command->args) {
// 		return ;
// 	}
//
// 	current = minishell->bt_env;
// 	prev = NULL;
// 	next = NULL;
// 	while (current->next)
// 	{
// 		if (ft_strncmp((char *)current->content, command->args[1].str, 4) == 0) 
// 		{
// 			next = current->next;
// 			free(current);
// 			prev->next = next;
// 			return ;
// 		}
// 		prev = current;
// 		current = current->next;
// 	}
// }
//
// void	handle_pwd(void)
// {
// 	char	*pwd;
//
// 	pwd = getenv("PWD");
// 	if(pwd == NULL)
// 		printf("Could not get pwd");
// 	else
// 		printf("%s", pwd);
// }
//
// void	handle_env(t_minishell *minishell)
// {
// 	int	i;
//
// 	i = 0;
// 	while (minishell->env[i])
// 	{
// 		printf("%s", minishell->env[i]);
// 		printf("\n");
// 		i++;
// 	}
// }
//
// void	handle_export(t_minishell *minishell, t_command *command)
// {
// 	ft_lstadd_back(&minishell->bt_env, ft_lstnew(command->args[1].str));
// }
//
// static void	print(void *str)
// {
// 	printf("env: %s\n", (char*)str);
// }
//
//
//
// void    handle_built_in(t_minishell *minishell)
// {
// 	if (is_build_in(minishell) == 0) 
// 	{
// 		printf("NOT BUILT_IN\n");
// 		return;
// 	}
// 	// create_env(minishell);
// 	//
// 	printf("%d\n", minishell->commands->i_cmd);
// 	if	(minishell->commands->i_cmd == 1)
// 	{
// 		printf("echo\n");
// 		handle_echo(minishell->commands, minishell->commands->args);
// 	}
// 	if (minishell->commands->i_cmd == 2) {
// 		handle_cd(minishell);	
// 	}
// 	// // handle_pwd();
// 	// handle_env(minishell);
// 	// handle_unset(minishell, minishell->commands);
// 	// printf("\n\n\n\n");
// 	// // ft_lstiter(minishell->bt_env, print);
// 	// minishell->env = update_env(minishell);
// 	// handle_env(minishell);
// 	// handle_export(minishell, minishell->commands);
// 	//handle_exit(minishell);
// }
//
//
// //
// // void	get_parsing_built_in(t_minishell *minishell)
// // {
// // 	char	*cmd;
// // 	int		i;
// //
// // 	i = 0;
// // 	while(minishell->args->str[i])
// // 	{
// // 		if(minishell->args->is_redir == 1)
// // 		{
// // 			i++;
// // 			continue;
// // 		}
// // 		if (minishell->args->str[i]) {
// //
// // 		}
// // 	}
// // }
//

