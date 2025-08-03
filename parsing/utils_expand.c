/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_expand.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haitaabe <haitaabe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 16:28:26 by haitaabe          #+#    #+#             */
/*   Updated: 2025/07/20 16:50:15 by haitaabe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static char	*allocate_result(const char *str)
{
	char	*res;

	res = (char *)ft_malloc(ft_strlen(str) + 1, 1);
	return (res);
}

static void	copy_trimmed(const char *str, char *res)
{
	int	i;
	int	j;
	int	in_space;

	i = 0;
	j = 0;
	in_space = 0;
	while (str[i])
	{
		if (is_space(str[i]))
		{
			if (!in_space && j > 0)
				res[j++] = ' ';
			in_space = 1;
		}
		else
		{
			res[j++] = str[i];
			in_space = 0;
		}
		i++;
	}
	res[j] = '\0';
}

char	*trim_and_squash_whitespace(const char *str)
{
	char	*res;

	res = allocate_result(str);
	if (!res)
		return (NULL);
	copy_trimmed(str, res);
	return (res);
}

char	*getenv_from_envp(char *var, char **envp)
{
	int	i;
	int	len;

	i = 0;
	len = ft_strlen(var);
	while (envp[i])
	{
		if (!ft_strncmp(envp[i], var, len) && envp[i][len] == '=')
			return (&envp[i][len + 1]);
		i++;
	}
	return (NULL);
}
