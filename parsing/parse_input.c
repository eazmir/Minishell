/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haitaabe <haitaabe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:23:10 by haitaabe          #+#    #+#             */
/*   Updated: 2025/07/23 11:41:48 by haitaabe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "parsing.h"

static int	handle_pipe(t_cmd **cmd, t_cmd **cmd_list)
{
	(*cmd)->pipe_to_next = 1;
	*cmd = new_cmd_node();
	if (!*cmd)
		return (0);
	add_cmd_to_list(cmd_list, *cmd);
	return (1);
}

static int	handle_heredoc_case(t_parse_state *state, t_context *ctx)
{
	handle_redir2(*state->cmd, state->tokens, state->i);
	(*state->cmd)->heredoc = 1;
	if (handle_heredoc(*state->cmd, state->tokens[*state->i], state->env,
			ctx) != 0)
		return (0);
	return (1);
}

static int	handle_redirections(t_cmd *cmd, char **tokens, int *i)
{
	handle_redir2(cmd, tokens, i);
	return (1);
}

static int	process_token(t_parse_state *state, t_context *ctx)
{
	char	*tok;

	tok = state->tokens[*state->i];
	if (!ft_strcmp(tok, "|"))
		return (handle_pipe(state->cmd, state->cmd_list));
	else if (!ft_strcmp(tok, "<<"))
		return (handle_heredoc_case(state, ctx));
	else if (!ft_strcmp(tok, "<") || !ft_strcmp(tok, ">") || !ft_strcmp(tok,
			">>"))
		return (handle_redirections(*state->cmd, state->tokens, state->i));
	else
		add_arg_to_cmd(*state->cmd, ft_strdup(tok));
	return (1);
}

t_cmd	*parse_tokens1(char **tokens, t_env *env, t_token *type, t_context *ctx)
{
	t_cmd			*cmd_list;
	t_cmd			*cmd;
	t_parse_state	state;
	int				i;

	cmd_list = NULL;
	cmd = NULL;
	i = 0;
	while (tokens[i])
	{
		if (!cmd_list)
		{
			cmd = new_cmd_node();
			if (!cmd)
				return (NULL);
			cmd_list = cmd;
		}
		state = (t_parse_state){&cmd, &cmd_list, tokens, type, env, &i};
		if (!process_token(&state, ctx))
			return (NULL);
		i++;
	}
	return (cmd_list);
}
