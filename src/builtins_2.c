/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: apodader <apodader@student.42barcel>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/09 15:11:42 by apodader          #+#    #+#             */
/*   Updated: 2024/01/03 23:02:43 by apodader         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "minishell.h"

void	ms_pwd(t_tools *tools)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (cwd)
	{
		ft_putendl_fd(cwd, 1);
		free(cwd);
	}
	else if (tools->pwd)
		ft_putendl_fd(tools->pwd, 1);
	else
	{
		ft_putendl_fd("pwd: cannot get current directory", 2);
		flush(tools, 1);
		exit(1);
	}
	flush(tools, 1);
	exit(0);
}

int	ms_env(t_tools *tools, int x)
{
	int		i;
	char	*eq;

	i = -1;
	while (tools->envp[++i])
	{
		eq = ft_strchr(tools->envp[i], '=');
		if (x == 0)
			ft_putstr_fd("declare -x ", 1);
		if (x == 0 && eq)
		{
			write(1, tools->envp[i], eq - tools->envp[i]);
			ft_putstr_fd("=\"", 1);
			ft_putstr_fd(eq + 1, 1);
			ft_putendl_fd("\"", 1);
		}
		else if (x == 0 || eq)
			ft_putendl_fd(tools->envp[i], 1);
	}
	if (x == 0)
		return (0);
	flush(tools, 1);
	exit(0);
}

static int	is_n_flag(char *arg)
{
	int	i;

	if (!arg || arg[0] != '-' || arg[1] != 'n')
		return (0);
	i = 1;
	while (arg[i] == 'n')
		i++;
	return (arg[i] == '\0');
}

void	ms_echo(t_simple_cmd *cmd, t_tools *tools)
{
	int	i;
	int	newline;

	i = 1;
	while (is_n_flag(cmd->arg[i]))
		i++;
	newline = (i == 1);
	while (cmd->arg[i])
	{
		ft_putstr_fd(cmd->arg[i], 1);
		if (cmd->arg[i + 1])
			ft_putchar_fd(' ', 1);
		i++;
	}
	if (newline)
		ft_putchar_fd('\n', 1);
	flush(tools, 1);
	exit(0);
}

int	ms_exit(t_tools *tools, t_simple_cmd *cmd)
{
	if (cmd && (cmd->na - cmd->nr > 2))
	{
		ft_putendl_fd("exit: Too many arguments", 2);
		return (g_status = 1);
	}
	if (cmd && (cmd->na - cmd->nr == 2))
		g_status = (int)parse_exit_arg(tools, cmd->arg[1]);
	flush(tools, 1);
	exit(g_status);
}
