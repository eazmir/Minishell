/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract_quoted.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haitaabe <haitaabe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 16:02:06 by haitaabe          #+#    #+#             */
/*   Updated: 2025/07/19 17:46:59 by haitaabe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	get_quoted_length(const char *input, int *i, char quote,
		t_token *type)
{
	int	len;

	len = 0;
	while (input[*i] && input[*i] != quote)
	{
		type->flags = true;
		(*i)++;
		len++;
	}
	return (len);
}

char	*extract_quoted(const char *input, int *i, int *is_single,
		t_token *type)
{
	char	quote;
	char	*str;
	int		start;
	int		len;

	quote = input[*i];
	*is_single = (quote == '\'');
	if (quote != '\'' && quote != '"')
		return (NULL);
	(*i)++;
	start = *i;
	len = get_quoted_length(input, i, quote, type);
	if (input[*i] != quote)
		return (NULL);
	(*i)++;
	str = (char *)ft_malloc((len + 1), 1);
	if (!str)
		return (NULL);
	ft_strncpy(str, &input[start], len);
	str[len] = 0;
	return (str);
}
