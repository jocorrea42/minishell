/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: apodader <apodader@student.42barcel>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/05 17:17:58 by apodader          #+#    #+#             */
/*   Updated: 2024/01/03 22:57:13 by apodader         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_exit(t_error err, t_tools *tools)
{
	if (err == MALLOC)
		ft_putendl_fd("Error: Failed to allocate memory", 2);
	else if (err == FORK)
		ft_putendl_fd("Error: Failed to fork a process", 2);
	else if (err == PIPE_ERR)
		ft_putendl_fd("Error: Failed to create a pipe", 2);
	else if (err == DUP)
		ft_putendl_fd("Error: Failed to duplicate a file", 2);
	else if (err == OPEN)
		ft_putendl_fd("Error: Failed to open a file", 2);
	flush(tools, 1);
	exit(1);
}

int	ft_error(t_error err)
{
	g_status = 1;
	if (err == SYNTAX)
		g_status = 2;
	if (err == ENV)
		ft_putendl_fd("Error: Invalid environment variable", 2);
	else if (err == SYNTAX)
		ft_putendl_fd("Error: Invalid syntax", 2);
	else if (err == CD)
		ft_putendl_fd("cd: Too many arguments", 2);
	else if (err == NO_DIR)
		ft_putendl_fd("cd: No such file or directory", 2);
	else if (err == OLDPWD)
		ft_putendl_fd("cd: OLDPWD not set", 2);
	else if (err == NO_HOME)
		ft_putendl_fd("cd: HOME not set", 2);
	return (-1);
}

int	quote_error(int quote)
{
	if (quote == 34)
		ft_putendl_fd("Error: unclosed dquotes", 2);
	else
		ft_putendl_fd("Error: unclosed quotes", 2);
	g_status = 1;
	return (-1);
}

void	exit_numeric_error(t_tools *tools)
{
	ft_putendl_fd("exit: Numeric argument required", 2);
	flush(tools, 1);
	exit(2);
}

void	exec_err(char *cmd, int status, t_tools *tools)
{
	ft_putstr_fd(cmd, 2);
	if (status == 127)
		ft_putendl_fd(": Command not found", 2);
	else
		ft_putendl_fd(": Permission denied", 2);
	flush(tools, 1);
	exit(status);
}
