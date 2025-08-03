/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haitaabe <haitaabe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 17:10:30 by haitaabe          #+#    #+#             */
/*   Updated: 2025/07/23 11:48:28 by haitaabe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "parsing.h"

int	is_special_char(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

void	handle_special_token(char *line, t_token_state *s)
{
	if ((line[s->i] == '<' && line[s->i + 1] == '<') || (line[s->i] == '>'
			&& line[s->i + 1] == '>'))
	{
		s->tokens[s->j++] = ft_substr(line, s->i, 2);
		s->i += 2;
	}
	else
	{
		s->tokens[s->j++] = ft_substr(line, s->i, 1);
		s->i++;
	}
}

static int	handle_quoted(char *line, t_token_state *s, char *token_buf,
		t_token *type)
{
	int		is_single;
	char	*word;
	char	*expanded;

	is_single = 0;
	word = extract_quoted(line, &s->i, &is_single, type);
	if (!word)
	{
		print_error2("bash: syntax error near unexpected token", "`newline'");
		g_exit_status = 2;
		return (1);
	}
	if (is_single)
		expanded = ft_strdup(word);
	else
		expanded = expand_variables(word, s->env_path, g_exit_status, 0);
	ft_strcat(token_buf, expanded);
	s->has_token = 1;
	return (0);
}

static void	handle_unquoted(char *line, t_token_state *s, char *token_buf)
{
	int		start;
	char	*word;
	char	*expanded;

	start = s->i;
	while (line[s->i] && !is_space(line[s->i]) && !is_special_char(line[s->i])
		&& line[s->i] != '"' && line[s->i] != '\'')
		s->i++;
	if (s->i > start)
	{
		word = ft_substr(line, start, s->i - start);
		expanded = expand_variables(word, s->env_path, g_exit_status, 1);
		ft_strcat(token_buf, expanded);
		s->has_token = 1;
	}
}

int	handle_non_special(char *line, t_token_state *s, char *token_buf,
		t_token *type)
{
	if (line[s->i] == '\'' || line[s->i] == '"')
	{
		if (handle_quoted(line, s, token_buf, type) != 0)
			return (1);
	}
	else
		handle_unquoted(line, s, token_buf);
	return (0);
}
