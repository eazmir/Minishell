/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_variable.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haitaabe <haitaabe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 16:31:45 by haitaabe          #+#    #+#             */
/*   Updated: 2025/07/20 16:45:00 by haitaabe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	handle_special_var(const char *input, int i, char **result,
		t_expand_ctx *ctx)
{
	if (input[i] == '?')
	{
		ctx->exit_code = ft_itoa_custom(ctx->exit_status);
		*result = strjoin_and_free(*result, ctx->exit_code);
		return (i + 1);
	}
	else if (input[i] == '0')
	{
		write(1, "Minishell\n", 10);
		return (i + 1);
	}
	return (-1);
}

static void	handle_var_value(char **result, t_expand_ctx *ctx, char *value)
{
	char	*to_add;

	if (ctx->split)
		to_add = trim_and_squash_whitespace(value);
	else
		to_add = ft_strdup(value);
	*result = strjoin_and_free(*result, to_add);
}

int	handle_variable(const char *input, int i, char **result, t_expand_ctx *ctx)
{
	int		start;
	char	*var_name;
	char	*value;
	int		special_ret;

	special_ret = handle_special_var(input, i, result, ctx);
	if (special_ret != -1)
		return (special_ret);
	if (input[i] && is_valid_var_char(input[i]))
	{
		start = i;
		while (is_valid_var_char(input[i]))
			i++;
		var_name = ft_substr(input, start, i - start);
		value = getenv_from_envp(var_name, ctx->envp);
		if (value)
			handle_var_value(result, ctx, value);
		return (i);
	}
	*result = strjoin_and_free_char(*result, '$');
	*result = strjoin_and_free_char(*result, input[i]);
	return (i + 1);
}
