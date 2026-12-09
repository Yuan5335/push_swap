/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybaassi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:26:27 by aybaassi          #+#    #+#             */
/*   Updated: 2026/12/07 16:26:29 by aybaassi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_flag(char *arg, char *flag)
{
	return (ft_strncmp(arg, flag, ft_strlen(flag) + 1) == 0);
}

static int	parse_flags(int argc, char **argv, t_data *data)
{
	int	i;

	i = 1;
	while (i < argc && ft_strncmp("--", argv[i], 2) == 0)
	{
		if (is_flag(argv[i], "--simple"))
			data->strategy = SIMPLE;
		else if (is_flag(argv[i], "--medium"))
			data->strategy = MEDIUM;
		else if (is_flag(argv[i], "--complex"))
			data->strategy = COMPLEX;
		else if (is_flag(argv[i], "--adaptive"))
			data->strategy = ADAPTIVE;
		else if (is_flag(argv[i], "--bench"))
			data->bench = 1;
		else
			error_exit(NULL);
		i++;
	}
	return (i);
}

void	free_split(char **strs)
{
	int	i;

	i = 0;
	while (strs[i])
		free(strs[i++]);
	free(strs);
}

static void	parse_one_arg(char *arg, t_data *data)
{
	t_stack	*new;
	char	**pieces;
	int		i;
	long	n;

	pieces = ft_split(arg, ' ');
	if (!pieces)
		error_exit(data->a);
	if (!*pieces)
		split_error(pieces, &data->a);
	i = 0;
	while (pieces[i])
	{
		if (!is_number(pieces[i]))
			split_error(pieces, &data->a);
		n = ft_atol(pieces[i++]);
		if (n > INT_MAX || n < INT_MIN || is_dup(data->a, n))
			split_error(pieces, &data->a);
		new = stack_new((int)n);
		if (!new)
			split_error(pieces, &data->a);
		stack_add_back(&data->a, new);
	}
	free_split(pieces);
}

void	parse_args(int argc, char **argv, t_data *data)
{
	int	i;

	if (argc == 1)
		exit(EXIT_SUCCESS);
	i = parse_flags(argc, argv, data);
	if (argc == i)
		exit(EXIT_SUCCESS);
	while (i < argc)
		parse_one_arg(argv[i++], data);
}
