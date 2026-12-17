/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: apodader <apodader@student.42barcel>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/11 12:25:08 by apodader          #+#    #+#             */
/*   Updated: 2023/12/24 18:47:28 by apodader         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int argc, char **argv, char **envp)
{
	t_tools	tools;

	if (argc != 1)
	{
		ft_putendl_fd("Error: No arguments accepted", 2);
		return (1);
	}
	signal(SIGINT, handle_sigint);
	signal(SIGQUIT, SIG_IGN);
	g_status = 0;
	ft_bzero(&tools, sizeof(tools));
	tools.envp = ft_arrdup(envp);
	if (!tools.envp)
		return (1);
	while (argv)
	{
		find_pwd(&tools);
		minishell(&tools);
		flush(&tools, 0);
	}
	return (0);
}
