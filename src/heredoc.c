/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: apodader <apodader@student.42barcel>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/02 13:26:44 by jocorrea          #+#    #+#             */
/*   Updated: 2023/12/04 22:30:05 by apodader         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "minishell.h"

void	get_doc(char *end, int fd[2], t_tools *tools)
{
	char	*line;

	signal(SIGINT, SIG_DFL);
	line = readline("> ");
	while (line && (ft_strlen(line) != ft_strlen(end)
			|| ft_strncmp(end, line, ft_strlen(end))))
	{
		write(fd[1], line, ft_strlen(line));
		write(fd[1], "\n", 1);
		free(line);
		line = readline("> ");
	}
	close(fd[0]);
	close(fd[1]);
	free(line);
	flush(tools, 1);
	exit(0);
}

int	heredoc(char *end, t_tools *tools)
{
	int		fd[2];
	int		status;
	pid_t	pid;

	if (pipe(fd) == -1)
		ft_exit(PIPE_ERR, tools);
	signal(SIGINT, SIG_IGN);
	pid = fork();
	if (pid < 0)
		ft_exit(FORK, tools);
	if (pid == 0)
		get_doc(end, fd, tools);
	waitpid(pid, &status, 0);
	close(fd[1]);
	signal(SIGINT, handle_sigint);
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		g_status = 130;
		close(fd[0]);
		return (-1);
	}
	return (fd[0]);
}

void	close_heredocs(t_simple_cmd *cmd)
{
	t_redir	*rd;

	while (cmd)
	{
		rd = cmd->rd;
		while (rd)
		{
			if (rd->tk == LESS_LESS && rd->fd >= 0)
				close(rd->fd);
			if (rd->tk == LESS_LESS)
				rd->fd = -2;
			rd = rd->next;
		}
		cmd = cmd->next;
	}
}

int	check_heredoc(t_simple_cmd *cmd, t_tools *tools)
{
	t_simple_cmd	*tmp;
	t_redir			*rd;

	tmp = cmd;
	while (tmp)
	{
		rd = tmp->rd;
		while (rd)
		{
			if (rd->tk == LESS_LESS)
			{
				rd->fd = heredoc(rd->arg, tools);
				if (rd->fd == -1)
				{
					close_heredocs(cmd);
					return (-1);
				}
			}
			rd = rd->next;
		}
		tmp = tmp->next;
	}
	return (0);
}
