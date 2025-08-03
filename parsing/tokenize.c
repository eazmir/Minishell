/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haitaabe <haitaabe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:45:42 by haitaabe          #+#    #+#             */
/*   Updated: 2025/07/23 11:49:58 by haitaabe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "parsing.h"

static int	tokenize_special(char *input, int *i, t_token **tokens)
{
	char	*word;

	word = extract_special(input, i);
	if (!word)
		return (0);
	add_token(tokens, new_token(get_token_type(word), word));
	return (1);
}

static int	append_token_content(char *input, int *i, char *buf, t_token *type)
{
	char	*quoted;
	char	*word;
	int		is_single;

	if (input[*i] == '\'' || input[*i] == '\"')
	{
		is_single = 0;
		quoted = extract_quoted(input, i, &is_single, type);
		if (!quoted)
		{
			print_error2("bash: syntax error near unexpected token",
				"`newline'");
			return (-1);
		}
		ft_strcat(buf, quoted);
	}
	else
	{
		word = extract_word(input, i);
		ft_strcat(buf, word);
	}
	return (1);
}

static int	tokenize_word(char *input, int *i, t_token **tokens, t_token *type)
{
	char	token_buf[4096];
	int		has_token;
	int		res;

	ft_bzero(token_buf, 4096);
	has_token = 0;
	while (input[*i] && !is_space(input[*i]) && !is_special(input[*i]))
	{
		res = append_token_content(input, i, token_buf, type);
		if (res == -1)
			return (-1);
		has_token = 1;
	}
	if (has_token)
		add_token(tokens, new_token(WORD, ft_strdup(token_buf)));
	return (1);
}

t_token	*tokenize_input(char *input, t_token *type)
{
	int		i;
	t_token	*tokens;
	int		ret;

	i = 0;
	tokens = NULL;
	while (input[i])
	{
		if (is_space(input[i]))
			skip_spaces(input, &i);
		else if (is_special(input[i]))
			tokenize_special(input, &i, &tokens);
		else
		{
			ret = tokenize_word(input, &i, &tokens, type);
			if (ret == -1)
				return (NULL);
		}
	}
	return (tokens);
}
