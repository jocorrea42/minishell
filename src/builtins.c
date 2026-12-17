/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: apodader <apodader@student.42barcel>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/09 13:10:52 by apodader          #+#    #+#             */
/*   Updated: 2024/01/03 22:30:37 by apodader         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "minishell.h"

static int	valid_id(char *arg, int allow_eq)
{
	int	i;

	i = 0;
	if (!ft_isalpha(arg[0]) && arg[0] != '_')
		return (0);
	while (arg[++i] && !(allow_eq && arg[i] == '='))
	{
		if (!ft_isalnum(arg[i]) && arg[i] != '_')
			return (0);
	}
	return (1);
}

void	update_paths(t_tools *tools, char *old_cwd)
{
	char	*tmp;
	char	**argv;

	argv = ft_calloc(3, sizeof(char *));
	if (!argv)
		ft_exit(MALLOC, tools);
	argv[0] = ft_strdup("42");
	tmp = getcwd(NULL, 0);
	if (argv[0] && tmp)
	{
		argv[1] = ft_strjoin("PWD=", tmp);
		if (argv[1])
			ms_export(tools, argv);
		free(argv[1]);
		argv[1] = NULL;
		if (old_cwd)
			argv[1] = ft_strjoin("OLDPWD=", old_cwd);
		if (argv[1])
			ms_export(tools, argv);
	}
	free(tmp);
	free(old_cwd);
	free_arr(argv);
}

int	ms_cd(t_tools *tools, t_simple_cmd *cmd)
{
	char	*old_cwd;
	char	*dest;

	g_status = 0;
	if (cmd->na - cmd->nr > 2)
		return (ft_error(CD));
	dest = cmd->arg[1];
	if (!dest)
		dest = tools->home;
	else if (!ft_strncmp(dest, "-", 2))
		dest = tools->old_pwd;
	if (!dest && cmd->arg[1])
		return (ft_error(OLDPWD));
	if (!dest)
		return (ft_error(NO_HOME));
	old_cwd = getcwd(NULL, 0);
	if (chdir(dest) == -1)
	{
		free(old_cwd);
		return (ft_error(NO_DIR));
	}
	update_paths(tools, old_cwd);
	return (0);
}

int	ms_export(t_tools *tools, char **arg)
{
	int	i;
	int	x;

	i = 0;
	g_status = 0;
	if (!arg[1])
		return (ms_env(tools, 0));
	while (arg[++i])
	{
		if (!valid_id(arg[i], 1))
		{
			id_error("export: ", arg[i]);
			continue ;
		}
		x = var_exists(tools->envp, arg[i]);
		if (x >= 0)
			change_var(tools, arg[i], x);
		else if (ft_strchr(arg[i], '='))
			add_var(tools, arg[i]);
	}
	return (0);
}

int	ms_unset(t_tools *tools, t_simple_cmd *cmd)
{
	int	i;
	int	j;

	i = 0;
	g_status = 0;
	while (cmd->arg[++i])
	{
		if (!valid_id(cmd->arg[i], 0))
		{
			id_error("unset: ", cmd->arg[i]);
			continue ;
		}
		j = -1;
		while (tools->envp[++j])
		{
			if (!ft_strncmp(tools->envp[j], cmd->arg[i],
					ft_strlen(cmd->arg[i]))
				&& tools->envp[j][ft_strlen(cmd->arg[i])] == '=')
			{
				rm_var(tools, j);
				break ;
			}
		}
	}
	return (0);
}
