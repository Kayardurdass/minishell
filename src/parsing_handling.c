/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_handling.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nsaid <nsaid@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/12 16:27:26 by nsaid             #+#    #+#             */
/*   Updated: 2025/05/12 19:14:57 by nsaid            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int count_target(char *string, char c)
{
    int i;
    int count;

    i = 0;
    count = 0;
    while (string[i])
    {
        if (string[i] == c)
            count++;
        i++;
    }
    return (i);
}
int handle_error(char *string)
{
    // only impair ("") or (')
    if ((count_target(string, '\'') % 2 != 0) || (count_target(string, '"') % 2 != 0))
    {
        return (1);
    }
    return (0);
}

// char    handle_format(char *string)
// {
//     // ignore (') '"''g''"' -> "g"
//     if ()
//     {
//         /* code */
//     }
    
    
// }
char	*handle_string(char *option, char *string)
{
    if (handle_error(string) == 1)
        printf("Error :handle_error\n");
    // ignore (") (') echo a"a"a -> aaa
    // ignore echo hi;/
    // only double \\

    return (string);
}

