/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aybaassi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:25:08 by aybaassi          #+#    #+#             */
/*   Updated: 2026/12/07 16:25:10 by aybaassi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

static void	read_ops(t_data *data)
{
	char	*line;

	while (1)
	{
		line = get_next_line(0);
		if (!line)
			break ;
		if (!apply_op(line, data))
		{
			while (line)
			{
				free(line);
				line = get_next_line(0);
			}
			stack_clear(data->a);
			stack_clear(data->b);
			error_exit(NULL);
		}
		free(line);
	}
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

static void	parse_args_checker(int argc, char **argv, t_data *data)
{
	int	i;

	i = 1;
	if (argc == i)
		exit(EXIT_SUCCESS);
	while (i < argc)
		parse_one_arg(argv[i++], data);
}

int	main(int argc, char **argv)
{
	t_data	data;

	data_init(&data);
	parse_args_checker(argc, argv, &data);
	read_ops(&data);
	if (compute_disorder(data.a) == 0 && !data.b)
		ft_putstr_fd("OK\n", 1);
	else
		ft_putstr_fd("KO\n", 1);
	stack_clear(data.a);
	stack_clear(data.b);
	return (0);
}
