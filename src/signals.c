/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: apodader <apodader@student.42barcel>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/17 15:51:46 by apodader          #+#    #+#             */
/*   Updated: 2023/11/17 15:51:46 by apodader         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_status;

void	handle_sigint(int sig)
{
	if (sig == SIGINT)
	{
		g_status = 130;
		write(1, "\n", 1);
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
	}
}

int	wait_children(int count, pid_t last)
{
	int		status;
	int		result;
	pid_t	pid;

	result = 0;
	while (count-- > 0)
	{
		pid = wait(&status);
		if (pid == last)
		{
			if (WIFEXITED(status))
				result = WEXITSTATUS(status);
			else if (WIFSIGNALED(status))
				result = 128 + WTERMSIG(status);
		}
	}
	return (result);
}

void	id_error(char *who, char *arg)
{
	g_status = 1;
	ft_putstr_fd(who, 2);
	ft_putstr_fd(arg, 2);
	ft_putendl_fd(": not a valid identifier", 2);
}

long long	parse_exit_arg(t_tools *tools, char *arg)
{
	int			i;
	int			sign;
	long long	val;

	i = 0;
	sign = 1;
	val = 0;
	if (arg[i] == '+' || arg[i] == '-')
	{
		if (arg[i] == '-')
			sign = -1;
		i++;
	}
	if (!arg[i])
		exit_numeric_error(tools);
	while (arg[i])
	{
		if (!ft_isdigit(arg[i]) || val > 100000000000LL)
			exit_numeric_error(tools);
		val = val * 10 + (arg[i] - '0');
		i++;
	}
	return (sign * val);
}

void	exec_from_path(t_tools *tools, t_simple_cmd *cmd)
{
	int		i;
	int		denied;
	char	*mycmd;

	denied = 0;
	i = -1;
	while (tools->paths && tools->paths[++i])
	{
		mycmd = ft_strjoin(tools->paths[i], cmd->arg[0]);
		if (!mycmd)
			ft_exit(MALLOC, tools);
		if (access(mycmd, F_OK) == 0)
		{
			if (access(mycmd, X_OK) == 0)
				execve(mycmd, cmd->arg, tools->envp);
			denied = 1;
		}
		free(mycmd);
	}
	exec_err(cmd->arg[0], 127 - denied, tools);
}
