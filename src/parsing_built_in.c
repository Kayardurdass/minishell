/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_built_in.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 17:12:49 by nsaid             #+#    #+#             */
/*   Updated: 2025/06/24 21:18:04 by uanglade         ###   ########.fr       */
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

// int	is_build_in(char *cmd, char *option)
// {
// 	t_args	command;
//
// 	if (strncmp(cmd, "echo", 10) == 0 && strncmp(option, "-n", 10) == 0)
// 		return (command.i_cmd = 1);
// 	if (strncmp(cmd, "cd", 10) == 0)
// 		return (command.i_cmd = 2);
// 	if (strncmp(cmd, "pwd", 10) == 0 && option == NULL)
// 		return (command.i_cmd = 3);
// 	if (strncmp(cmd, "export", 10) == 0 && option == NULL)
// 		return (command.i_cmd = 4);
// 	if (strncmp(cmd, "unset", 10) == 0 && option == NULL)
// 		return (command.i_cmd = 5);
// 	if (strncmp(cmd, "env", 10) == 0 && option == NULL)
// 		return (command.i_cmd = 6);
// 	if (strncmp(cmd, "exit", 10) == 0 && option == NULL)
// 		return (command.i_cmd = 7);
// 	return (0);
// }
//
// void	handle_cd(t_minishell *minishell)
// {
// 	int	is_succes;
//
// 	is_succes = 0;
// 	if (args->arg == NULL)
// 	{
// 		printf("Invalid Path");
// 		return ;
// 	}
//
// 	is_succes = chdir(args->arg);
//
//
// 	if (is_succes == -1)
// 	{
// 		printf("Invalid Path");
// 		return;
// 	}
// 	if (is_succes == 0)
// 	{
// 		printf("MOVED");
// 	}
//
// }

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
	// handle_cd(minishell->args);	
	create_env(minishell);
	minishell->env = update_env(minishell);
	ft_lstiter(minishell->bt_env, print);
	printf("\n\n\n\n");
	handle_pwd();
	printf("\n\n\n\n");
	handle_env(minishell);	
	printf("\n\n\n\n");
	
	//handle_export(minishell);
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


