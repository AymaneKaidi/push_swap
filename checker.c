/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akaidi <akaidi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 01:34:18 by akaidi            #+#    #+#             */
/*   Updated: 2026/12/01 15:56:18 by akaidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	parse_checker_args(t_ps *ps, int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		parse_numbers(ps, argv[i]);
		i++;
	}
	if (ps->a.size == 0)
		exit_error(ps);
}

static int	read_line(char *buf)
{
	char	c;
	int		i;
	int		r;

	i = 0;
	r = read(0, &c, 1);
	while (r > 0)
	{
		if (c == '\n')
		{
			buf[i] = '\0';
			return (1);
		}
		if (i >= 4)
			return (-1);
		buf[i++] = c;
		r = read(0, &c, 1);
	}
	if (r < 0 || i > 0)
		return (-1);
	return (0);
}

static void	read_and_exec(t_ps *ps)
{
	char	buf[8];
	int		status;

	status = read_line(buf);
	while (status == 1)
	{
		if (!exec_op(ps, buf))
			exit_error(ps);
		status = read_line(buf);
	}
	if (status == -1)
		exit_error(ps);
}

int	main(int argc, char **argv)
{
	t_ps	ps;

	if (argc < 2)
		return (0);
	ft_bzero(&ps, sizeof(t_ps));
	ps.print_ops = false;
	parse_checker_args(&ps, argc, argv);
	read_and_exec(&ps);
	if (is_stack_sorted(&ps.a) && ps.b.size == 0)
		ft_putendl_fd("OK", 1);
	else
		ft_putendl_fd("KO", 1);
	free_stack(&ps.a);
	free_stack(&ps.b);
	return (0);
}
