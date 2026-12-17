/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: apodader <apodader@student.42barcel>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/17 14:32:47 by apodader          #+#    #+#             */
/*   Updated: 2023/11/17 14:32:47 by apodader         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	tools_init(t_tools *tools)
{
	tools->slist = NULL;
	tools->cmds = NULL;
	tools->pid = 0;
	tools->rd = 0;
	tools->reset = 1;
	parse_envp(tools);
	return (1);
}

void	free_cmd(t_simple_cmd *cmd)
{
	t_redir			*rd;
	t_simple_cmd	*tmp;

	while (cmd)
	{
		tmp = cmd->next;
		if (cmd->arg)
			free(cmd->arg);
		while (cmd->rd)
		{
			rd = cmd->rd->next;
			free(cmd->rd);
			cmd->rd = rd;
		}
		free(cmd);
		cmd = tmp;
	}
}

int	flush(t_tools *tools, int x)
{
	if (x && tools->envp)
	{
		clear_history();
		free_arr(tools->envp);
		tools->envp = NULL;
	}
	if (tools->paths)
		free_arr(tools->paths);
	tools->paths = NULL;
	free(tools->pwd);
	tools->pwd = NULL;
	free(tools->old_pwd);
	tools->old_pwd = NULL;
	free(tools->home);
	tools->home = NULL;
	free(tools->args);
	tools->args = NULL;
	if (tools->cmds)
		free_cmd(tools->cmds);
	tools->cmds = NULL;
	if (tools->slist)
		ft_clearlist(tools->slist);
	tools->slist = NULL;
	return (0);
}

int	expander(t_scanner *lst, t_tools *tools)
{
	int			i;
	int			quoted;

	while (lst)
	{
		i = 0;
		quoted = lst->str && (ft_strchr(lst->str, 34)
				|| ft_strchr(lst->str, 39));
		if (lst->str)
			i = dollar_sign(lst, 0, 0, tools);
		if (i == -1)
			return (-1);
		if (lst->str && !lst->str[0] && !quoted)
		{
			free(lst->str);
			lst->str = NULL;
		}
		lst = lst->next;
	}
	return (0);
}

int	minishell(t_tools *tools)
{
	tools_init(tools);
	tools->args = readline("\033[1;32mminishell> \033[0m");
	if (tools->args == NULL)
		ms_exit(tools, tools->cmds);
	if (!tools->args[0])
		return (0);
	add_history(tools->args);
	if (scanner(tools->args, tools) == -1)
		return (0);
	if (expander(tools->slist, tools) == -1)
		return (0);
	if (parser(&tools) == -1)
		return (0);
	executor(tools);
	return (0);
}
