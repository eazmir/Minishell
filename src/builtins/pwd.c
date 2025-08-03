/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eazmir <eazmir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 09:58:08 by eazmir            #+#    #+#             */
/*   Updated: 2025/06/30 18:13:14 by eazmir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	print_exit_error(int option, char **args)
{
	if (option == 1)
	{
		write(2, "exit\n", 5);
		write(2, "minishell: ", 12);
		write(2, "exit: too many arguments", 25);
		write(2, "\n", 1);
	}
	if (option == 2)
	{
		write(2, "minishell: ", 12);
		write(2, "exit: ", 6);
		write(2, args[1], ft_strlen(args[1]));
		ft_putstr_fd(": numeric argument required", 2);
		write(2, "\n", 1);
	}
	if (option == 3)
	{
		write(2, "minishell: ", 12);
		write(2, "exit: ", 6);
		ft_putstr_fd("numeric argument required: ", 2);
		write(2, args[1], ft_strlen(args[1]));
		write(2, "\n", 1);
	}
}

char	*getenv_path2(t_env *env, char *key)
{
	t_shell	*current;

	if (!env)
		return (NULL);
	current = env->env_list;
	while (current)
	{
		if (ft_strncmp(current->key, key, ft_strlen(key)) == 0)
			return (current->value);
		current = current->next;
	}
	return (NULL);
}

int	ft_pwd(t_env *env)
{
	char	*pwd;

	pwd = getenv_path2(env, "PWD");
	if (access(pwd, F_OK) == -1)
		ft_putendl_fd(env->save_path, 1);
	else
		ft_putendl_fd(pwd, 1);
	return (g_exit_status);
}
