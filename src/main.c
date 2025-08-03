/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haitaabe <haitaabe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 09:34:41 by eazmir            #+#    #+#             */
/*   Updated: 2025/07/24 14:10:07 by eazmir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "../parsing/parsing.h"

int			g_exit_status = 0;

char	*_getenv(t_env *env,char *value)
{
	t_shell	*current;

	if (!env)
		return (NULL);
	current = env->env_list;
	while (current)
	{
		if (ft_strncmp(current->key, value, ft_strlen(value)) == 0)
			return (current->value);
		current = current->next;
	}
	return (NULL);
}


char *get_display_path(char *pwd, t_env *env)
{
	char *home = _getenv(env, "HOME");
	size_t home_len = ft_strlen(home);

	if (ft_strncmp(pwd, home, home_len) == 0)
	{
		char *suffix = pwd + home_len;
		char *with_tilde = ft_strjoin("~", suffix);
		ft_malloc(0, true);
		return (with_tilde);
	}
	else
	{
		return (ft_strdup(pwd));
	}
}

char *prompt(t_env *env)
{
    char pwd[1024];
    char *USER; 
    char *join_at;
    char *join_prompt;
    char *join_space;
    char *join_color;
    char *final_prompt;
	char *desplay_path;


	getcwd(pwd, sizeof(pwd));
    USER = _getenv(env, "USER");
    join_color = ft_strjoin(GREEN, USER);
    join_at = ft_strjoin(join_color, ":");
    join_prompt = ft_strjoin(join_at, NC BLUE " ");
	desplay_path = get_display_path(pwd,env);
    join_space = ft_strjoin(join_prompt, desplay_path);
    final_prompt = ft_strjoin(join_space, NC "$ ");
    free(join_space);
    return (final_prompt);
}

t_shell	*init_shell_node(void)
{
	t_shell	*node;

	node = ft_malloc(sizeof(t_shell), 1);
	if (!node)
		return (NULL);
	node->args = NULL;
	node->flags = false;
	node->key = NULL;
	node->value = NULL;
	node->next = NULL;
	return (node);
}

t_context	*init_context(void)
{
	t_context	*ctx;

	ctx = ft_malloc(sizeof(t_context), 1);
	if (!ctx)
		return (NULL);
	ctx->prev_pipe = -1;
	ctx->index = 0;
	ctx->status = 0;
	ctx->last_pid = -1;
	ctx->env = NULL;
	ctx->detcted_syntax_error = false;
	ctx->fdpipe[0] = -1;
	ctx->fdpipe[1] = -1;
	ctx->pids = NULL;
	return (ctx);
}

void	ft_readline(t_cmd *cmd, t_shell *shell, t_context *ctx, t_env *env_var)
{
	char	*input;
	t_token	*type;

	type = (t_token *)ft_malloc(sizeof(t_token), 1);
	while (1)
	{
		input = readline(prompt(env_var));
		if (!input)
		{
			ft_putendl_fd("exit", 1);
			(ft_malloc(0, 0), exit(g_exit_status));
		}
		if (*input)
			add_history(input);
		cmd = parse_input(input, env_var, ctx, type);
		if (cmd && cmd->args && cmd->args[0]
			&& is_parent_only_builtin(cmd->args[0]) && cmd->pipe_to_next != 1
			&& !cmd->infile && !cmd->outfile)
			run_builtins(cmd, shell, env_var, ctx);
		else
			execute_commands(cmd, ctx, shell, env_var);
		free(input);
	}
}

int	main(int argc, char **argv, char **env)
{
	t_cmd		*cmd;
	t_context	*ctx;
	t_shell		*shell;
	t_env		*env_var;

	(void)argc;
	(void)argv;
	cmd = NULL;
	ctx = init_context();
	shell = init_shell_node();
	env_var = init_env(env);
	signals_handler();
	ft_readline(cmd, shell, ctx, env_var);
	ft_malloc(0, 0);
}
