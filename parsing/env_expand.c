/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_expand.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haitaabe <haitaabe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:24:10 by haitaabe          #+#    #+#             */
/*   Updated: 2025/07/20 16:32:38 by haitaabe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static char	*expand_loop(const char *input, t_expand_ctx *ctx)
{
	char	*result;
	int		i;

	result = ft_strdup("");
	i = 0;
	while (input[i])
	{
		if (input[i] == '$')
			i = handle_variable(input, i + 1, &result, ctx);
		else
			result = strjoin_and_free_char(result, input[i++]);
	}
	return (result);
}

char	*expand_variables(const char *input, char **envp, int status, int split)
{
	t_expand_ctx	ctx;

	ctx.envp = envp;
	ctx.exit_status = status;
	ctx.split = split;
	ctx.exit_code = NULL;
	return (expand_loop(input, &ctx));
}
