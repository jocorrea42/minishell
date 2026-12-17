/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lst_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: apodader <apodader@student.42barcel>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 11:20:41 by apodader          #+#    #+#             */
/*   Updated: 2023/12/28 11:20:41 by apodader         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_clearlist(t_scanner *lst)
{
	t_scanner	*tmp;

	if (!lst)
		return ;
	while (lst)
	{
		tmp = lst->next;
		if (lst->str)
			free(lst->str);
		free(lst);
		lst = tmp;
	}
}

t_scanner	*ft_lastlist(t_scanner *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
		lst = lst->next;
	return (lst);
}

t_redir	*redir_init(t_scanner *slist, t_tools *tools)
{
	t_redir	*redir;

	redir = (t_redir *)malloc(sizeof(t_redir));
	if (!redir)
		ft_exit(MALLOC, tools);
	redir->tk = slist->token;
	redir->arg = slist->next->str;
	redir->fd = -2;
	redir->next = NULL;
	return (redir);
}

int	redir_open(t_redir *rd)
{
	if (rd->tk == LESS_LESS)
		return (rd->fd);
	if (rd->tk == LESS)
		return (open(rd->arg, O_RDONLY));
	if (rd->tk == GREAT)
		return (open(rd->arg, O_WRONLY | O_CREAT | O_TRUNC, 0644));
	return (open(rd->arg, O_WRONLY | O_CREAT | O_APPEND, 0644));
}
