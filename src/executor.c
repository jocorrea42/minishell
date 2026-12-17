/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: apodader <apodader@student.42barcel>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/28 15:33:42 by jocorrea          #+#    #+#             */
/*   Updated: 2024/01/03 22:56:51 by apodader         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "minishell.h"

static int	is_builtin(t_tools *tools, t_simple_cmd *cmd)
{
	if (!cmd->arg[0])
		return (0);
	else if (!ft_strncmp(cmd->arg[0], "echo", 5))
		ms_echo(cmd, tools);
	else if (!ft_strncmp(cmd->arg[0], "pwd", 4))
		ms_pwd(tools);
	else if (!ft_strncmp(cmd->arg[0], "env", 4))
		ms_env(tools, 1);
	else if (!ft_strncmp(cmd->arg[0], "cd", 3))
		ms_cd(tools, cmd);
	else if (!ft_strncmp(cmd->arg[0], "export", 7))
		ms_export(tools, cmd->arg);
	else if (!ft_strncmp(cmd->arg[0], "unset", 6))
		ms_unset(tools, cmd);
	else if (!ft_strncmp(cmd->arg[0], "exit", 5))
		ms_exit(tools, cmd);
	else
		return (0);
	return (1);
}

void	command_exec(t_tools *tools, t_simple_cmd *cmd)
{
	int		status;

	if (is_builtin(tools, cmd))
	{
		status = g_status;
		flush(tools, 1);
		exit(status);
	}
	if (!cmd->arg[0][0])
		exec_err(cmd->arg[0], 127, tools);
	if (ft_strchr(cmd->arg[0], '/'))
	{
		execve(cmd->arg[0], cmd->arg, tools->envp);
		exec_err(cmd->arg[0], 126 + (access(cmd->arg[0], F_OK) != 0), tools);
	}
	exec_from_path(tools, cmd);
}

void	ft_child(t_tools *tools, t_simple_cmd *cmd, int fd[2], int prev)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	if (prev != -1)
	{
		if (dup2(prev, STDIN_FILENO) < 0)
			ft_exit(DUP, tools);
		close(prev);
	}
	if (cmd->next)
	{
		close(fd[0]);
		if (dup2(fd[1], STDOUT_FILENO) < 0)
			ft_exit(DUP, tools);
		close(fd[1]);
	}
	if (cmd->rd && redir_driver(cmd, tools) == -1)
	{
		flush(tools, 1);
		exit(1);
	}
	close_heredocs(tools->cmds);
	if (cmd->arg[0])
		command_exec(tools, cmd);
	flush(tools, 1);
	exit(0);
}

pid_t	ft_fork(t_tools *tools, t_simple_cmd *cmd, int *prev)
{
	int		fd[2];
	pid_t	pid;

	fd[0] = -1;
	fd[1] = -1;
	if (cmd->next && pipe(fd) < 0)
		ft_exit(PIPE_ERR, tools);
	pid = fork();
	if (pid < 0)
		ft_exit(FORK, tools);
	if (pid == 0)
		ft_child(tools, cmd, fd, *prev);
	if (*prev != -1)
		close(*prev);
	*prev = -1;
	if (cmd->next)
	{
		close(fd[1]);
		*prev = fd[0];
	}
	return (pid);
}

int	executor(t_tools *tools)
{
	t_simple_cmd	*tmp;
	int				prev;
	int				count;
	pid_t			last;

	if (check_heredoc(tools->cmds, tools) == -1)
		return (0);
	if (!tools->cmds->next && is_parent_builtin(tools->cmds))
		return (run_parent_builtin(tools, tools->cmds));
	prev = -1;
	count = 0;
	last = 0;
	tmp = tools->cmds;
	signal(SIGINT, SIG_IGN);
	while (tmp)
	{
		last = ft_fork(tools, tmp, &prev);
		count++;
		tmp = tmp->next;
	}
	close_heredocs(tools->cmds);
	g_status = wait_children(count, last);
	signal(SIGINT, handle_sigint);
	return (EXIT_SUCCESS);
}
