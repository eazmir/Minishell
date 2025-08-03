/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eazmir <eazmir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 15:52:23 by eazmir            #+#    #+#             */
/*   Updated: 2025/06/30 18:07:35 by eazmir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

bool	is_n_flag(char *arg)
{
	int	i;

	if (!arg || arg[0] != '-')
		return (false);
	i = 1;
	if (!arg[i])
		return (false);
	while (arg[i])
	{
		if (arg[i] != 'n')
			return (false);
		i++;
	}
	return (true);
}

void	malti_line_skip(char **args, int *i, bool *newline)
{
	while (args[*i] && is_n_flag(args[*i]))
	{
		(*i)++;
		*newline = false;
	}
}

void	process_and_print(char **args, int *i, bool *newline)
{
	int	j;

	j = *i;
	while (args[j])
	{
		write(1, args[j], ft_strlen(args[j]));
		if (args[j + 1])
			write(1, " ", 1);
		j++;
	}
	if (*newline)
		write(1, "\n", 1);
}

int	ft_echo(char **args)
{
	int		i;
	bool	newline;

	i = 1;
	newline = true;
	if (!args[1])
	{
		write(1, "\n", 1);
		return (g_exit_status);
	}
	malti_line_skip(args, &i, &newline);
	process_and_print(args, &i, &newline);
	return (g_exit_status);
}
