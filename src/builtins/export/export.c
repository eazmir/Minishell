/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eazmir <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 18:08:16 by eazmir            #+#    #+#             */
/*   Updated: 2025/07/09 18:08:46 by eazmir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

char	*remove_plus(char *arg)
{
	int		i;
	int		j;
	char	*result;

	i = 0;
	j = 0;
	result = (char *)ft_malloc(ft_strlen(arg), 1);
	if (!result)
		return (NULL);
	while (arg[i])
	{
		if (arg[i] == '+' && arg[i + 1] == '=')
			i++;
		result[j++] = arg[i++];
	}
	result[j] = '\0';
	return (result);
}

void	helper_fuc_may(t_shell **shell, t_env *env, t_cmd *cmd)
{
	int		i;
	bool	flags;

	i = 1;
	flags = false;
	while (cmd->args[i])
	{
		(*shell)->plus = ft_strchr(cmd->args[i], '+');
		(*shell)->equal = ft_strchr(cmd->args[i], '=');
		if ((*shell)->plus && (*shell)->equal)
		{
			if ((*shell)->plus + 1 == (*shell)->equal)
			{
				if (join_key(cmd->args[i], env) == false)
					flags = true;
			}
			if (flags)
				add_back(&env->env_list,
					create_node(remove_plus(cmd->args[i])));
		}
		else
			add_node(shell, cmd->args[i], env);
		i++;
	}
}

int	ft_export1(t_shell **shell, t_cmd *cmd, t_env *env)
{
	if (!cmd->args[0])
		return (0);
	if (!cmd->args[1])
	{
		print_export(env);
		return (g_exit_status);
	}
	if (is_valid_export_syntax(cmd->args[1]) != 0)
	{
		g_exit_status = 1;
		return (g_exit_status);
	}
	helper_fuc_may(shell, env, cmd);
	return (g_exit_status);
}
