/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haitaabe <haitaabe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:19:54 by haitaabe          #+#    #+#             */
/*   Updated: 2025/07/23 11:51:01 by haitaabe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "parsing.h"

static int	process_non_special(char *line, t_token_state *s, t_token *type)
{
	ft_memset(s->token_buf, 0, sizeof(s->token_buf));
	s->has_token = 0;
	while (line[s->i] && !is_space(line[s->i]) && !is_special_char(line[s->i]))
	{
		if (handle_non_special(line, s, s->token_buf, type) != 0)
			return (1);
	}
	if (s->has_token && s->token_buf[0])
		s->tokens[s->j++] = ft_strdup(s->token_buf);
	return (0);
}

static void	process_special(char *line, t_token_state *s)
{
	if (line[s->i] && is_special_char(line[s->i]))
		handle_special_token(line, s);
}

char	**tokenize(char *line, t_env *env, t_token *type)
{
	t_token_state	s;

	s.i = 0;
	s.j = 0;
	s.tokens = (char **)ft_malloc(sizeof(char *) * MAX_TOKENS, 1);
	if (!s.tokens)
		return (NULL);
	s.env_path = list_to_array(env, NULL);
	while (line[s.i])
	{
		while (line[s.i] && is_space(line[s.i]))
			s.i++;
		if (!line[s.i])
			break ;
		if (process_non_special(line, &s, type))
			return (NULL);
		process_special(line, &s);
	}
	s.tokens[s.j] = NULL;
	return (s.tokens);
}
