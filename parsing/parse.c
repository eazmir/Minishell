/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haitaabe <haitaabe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:47:02 by haitaabe          #+#    #+#             */
/*   Updated: 2025/07/23 11:39:47 by haitaabe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	is_redirection(t_token *token)
{
	return (token->type == REDIR_IN || token->type == REDIR_OUT
		|| token->type == APPEND || token->type == HEREDOC);
}

static t_token	*process_redirection(t_cmd *cmd, t_token *token,
		t_cmd *cmd_list)
{
	(void)cmd_list;
	token = token->next;
	if (!token || token->type != WORD)
	{
		return (NULL);
	}
	handle_redir(cmd, &token);
	return (token->next);
}

static t_cmd	*create_pipe_node(t_cmd **cmd_list, t_cmd *cmd)
{
	t_cmd	*new_cmd;

	cmd->pipe_to_next = 1;
	new_cmd = new_cmd_node();
	if (!new_cmd)
	{
		return (NULL);
	}
	add_cmd_to_list(cmd_list, new_cmd);
	return (new_cmd);
}

static int	process_token(t_token **tokens, t_cmd **cmd, t_cmd **cmd_list)
{
	if ((*tokens)->type == WORD)
		add_arg_to_cmd(*cmd, (*tokens)->value);
	else if (is_redirection(*tokens))
	{
		*tokens = process_redirection(*cmd, *tokens, *cmd_list);
		if (!*tokens)
			return (0);
		return (1);
	}
	else if ((*tokens)->type == PIPE)
	{
		*cmd = create_pipe_node(cmd_list, *cmd);
		if (!*cmd)
			return (0);
	}
	else
	{
		return (0);
	}
	*tokens = (*tokens)->next;
	return (1);
}

t_cmd	*parse_tokens(t_token *tokens)
{
	t_cmd	*cmd_list;
	t_cmd	*current;

	cmd_list = NULL;
	current = new_cmd_node();
	if (!current)
		return (NULL);
	add_cmd_to_list(&cmd_list, current);
	while (tokens)
	{
		if (!process_token(&tokens, &current, &cmd_list))
			return (NULL);
	}
	return (cmd_list);
}
