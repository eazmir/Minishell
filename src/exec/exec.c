/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haitaabe <haitaabe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 10:03:00 by eazmir            #+#    #+#             */
/*   Updated: 2025/07/07 14:36:44 by haitaabe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static void	parent_process(t_cmd *cmd, t_context *ctx)
{
	if (ctx->prev_pipe != -1)
		close(ctx->prev_pipe);
	if (cmd->next)
		close(ctx->fdpipe[1]);
}

static void	handle_signal_status(int status)
{
	if (WIFEXITED(status))
		g_exit_status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
		g_exit_status = 128 + WTERMSIG(status);
	if (g_exit_status == 130)
		printf("\n");
	if (g_exit_status == 131)
		printf("Quit (core dumped)\n");
}

static int	ft_count_cmd(t_cmd *cmd)
{
	int	i;

	i = 0;
	while (cmd)
	{
		cmd = cmd->next;
		i++;
	}
	return (i);
}

static void	wait_for_children(t_context *ctx)
{
	int	index;
	int	status;

	index = 0;
	status = 0;
	while (index < ctx->index)
	{
		waitpid(ctx->pids[index], &status, 0);
		index++;
	}
	if (ctx->detcted_syntax_error || ctx->status != 0)
	{
		ctx->status = 0;
		return ;
	}
	handle_signal_status(status);
}

int	execute_commands(t_cmd *cmd, t_context *ctx, t_shell *shell, t_env *env)
{
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	ctx->index = ft_count_cmd(cmd);
	ctx->pids = (pid_t *)ft_malloc((ctx->index * sizeof(pid_t)), 1);
	ctx->index = 0;
	while (cmd)
	{
		if (cmd->next)
			pipe(ctx->fdpipe);
		ctx->pids[ctx->index] = fork();
		if (ctx->pids[ctx->index] == 0)
		{
			(kill_process(), child_process(cmd, ctx, shell, env));
		}
		else
			parent_process(cmd, ctx);
		if (cmd->next)
			ctx->prev_pipe = ctx->fdpipe[0];
		else
			ctx->prev_pipe = -1;
		cmd = cmd->next;
		ctx->index++;
	}
	(wait_for_children(ctx), signals_handler());
	return (g_exit_status);
}
