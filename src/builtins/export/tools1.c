/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eazmir <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 12:17:19 by eazmir            #+#    #+#             */
/*   Updated: 2025/06/26 12:17:28 by eazmir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../include/minishell.h"

t_shell	*create_node(char *args)
{
	t_shell	*node;

	node = malloc(sizeof(t_shell));
	if (!node)
		return (NULL);
	node->key = extract_args(args, 'K');
	node->value = extract_args(args, 'V');
	node->next = NULL;
	return (node);
}

void	add_back(t_shell **head, t_shell *last)
{
	t_shell	*tmp;

	if (*head == NULL)
		*head = last;
	else
	{
		tmp = *head;
		while (tmp->next != NULL)
			tmp = tmp->next;
		tmp->next = last;
	}
}

void	update_env(t_shell **shell, char *args, t_env *env)
{
	t_shell	*tmp;
	char	*key;
	char	*value;

	(void)shell;
	key = extract_args(args, 'K');
	value = extract_args(args, 'V');
	tmp = env->env_list;
	while (tmp)
	{
		if (ft_strncmp(tmp->key, key, ft_strlen(key)) == 0
			&& ft_strlen(tmp->key) == ft_strlen(key))
		{
			free(tmp->value);
			tmp->value = value;
			free(key);
			return ;
		}
		tmp = tmp->next;
	}
	free(key);
	free(value);
	add_back(&env->env_list, create_node(args));
}

bool	join_key(char *args, t_env *env)
{
	t_shell	*tmp;

	env->key = extract_keys(args, 'K');
	env->value = extract_keys(args, 'V');
	tmp = env->env_list;
	while (tmp)
	{
		if (ft_strncmp(tmp->key, env->key, ft_strlen(env->key)) == 0)
		{
			if (!tmp->value)
			{
				env->join = env->value + 1;
				tmp->value = env->join;
				return (true);
			}
			else
			{
				env->join = ft_strjoin(tmp->value, env->value + 1);
				tmp->value = env->join;
				return (true);
			}
		}
		tmp = tmp->next;
	}
	return (free(env->key), free(env->value), false);
}

void	add_node(t_shell **shell, char *last, t_env *env)
{
	if (!last)
		return ;
	else
		update_env(shell, last, env);
}
