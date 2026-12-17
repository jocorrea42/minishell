/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: apodader <apodader@student.42barcel>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/20 12:53:33 by apodader          #+#    #+#             */
/*   Updated: 2024/01/03 22:53:19 by apodader         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "minishell.h"

static int	apply_redir(t_redir *rd, t_tools *tools)
{
	int	fd;
	int	target;

	target = STDOUT_FILENO;
	if (rd->tk == LESS || rd->tk == LESS_LESS)
		target = STDIN_FILENO;
	fd = redir_open(rd);
	if (fd < 0)
	{
		ft_putstr_fd("minishell: ", 2);
		perror(rd->arg);
		return (-1);
	}
	if (dup2(fd, target) < 0)
		ft_exit(DUP, tools);
	if (fd != target)
		close(fd);
	if (rd->tk == LESS_LESS)
		rd->fd = -2;
	return (0);
}

int	redir_driver(t_simple_cmd *cmd, t_tools *tools)
{
	t_redir	*rd;

	rd = cmd->rd;
	while (rd)
	{
		if (apply_redir(rd, tools) == -1)
			return (-1);
		rd = rd->next;
	}
	return (0);
}

int	is_parent_builtin(t_simple_cmd *cmd)
{
	if (!cmd->arg || !cmd->arg[0])
		return (0);
	return (!ft_strncmp(cmd->arg[0], "cd", 3)
		|| !ft_strncmp(cmd->arg[0], "export", 7)
		|| !ft_strncmp(cmd->arg[0], "unset", 6)
		|| !ft_strncmp(cmd->arg[0], "exit", 5));
}

int	pre_exec(t_tools *tools, t_simple_cmd *cmd)
{
	if (!ft_strncmp(cmd->arg[0], "exit", 5))
		ms_exit(tools, cmd);
	else if (!ft_strncmp(cmd->arg[0], "export", 7))
		ms_export(tools, cmd->arg);
	else if (!ft_strncmp(cmd->arg[0], "unset", 6))
		ms_unset(tools, cmd);
	else if (!ft_strncmp(cmd->arg[0], "cd", 3))
		ms_cd(tools, cmd);
	else
		return (0);
	return (1);
}

int	run_parent_builtin(t_tools *tools, t_simple_cmd *cmd)
{
	tools->fd_in = dup(STDIN_FILENO);
	tools->fd_out = dup(STDOUT_FILENO);
	if (cmd->rd && redir_driver(cmd, tools) == -1)
		g_status = 1;
	else
		pre_exec(tools, cmd);
	if (tools->fd_in >= 0)
	{
		dup2(tools->fd_in, STDIN_FILENO);
		close(tools->fd_in);
	}
	if (tools->fd_out >= 0)
	{
		dup2(tools->fd_out, STDOUT_FILENO);
		close(tools->fd_out);
	}
	close_heredocs(tools->cmds);
	return (0);
}
