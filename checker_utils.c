/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akaidi <akaidi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 01:32:45 by akaidi            #+#    #+#             */
/*   Updated: 2026/12/01 15:56:26 by akaidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	exec_swap_push(t_ps *ps, char *line)
{
	if (ft_strcmp(line, "sa") == 0)
		sa(ps);
	else if (ft_strcmp(line, "sb") == 0)
		sb(ps);
	else if (ft_strcmp(line, "ss") == 0)
		ss(ps);
	else if (ft_strcmp(line, "pa") == 0)
		pa(ps);
	else if (ft_strcmp(line, "pb") == 0)
		pb(ps);
	else
		return (0);
	return (1);
}

static int	exec_rotate(t_ps *ps, char *line)
{
	if (ft_strcmp(line, "ra") == 0)
		ra(ps);
	else if (ft_strcmp(line, "rb") == 0)
		rb(ps);
	else if (ft_strcmp(line, "rr") == 0)
		rr(ps);
	else if (ft_strcmp(line, "rra") == 0)
		rra(ps);
	else if (ft_strcmp(line, "rrb") == 0)
		rrb(ps);
	else if (ft_strcmp(line, "rrr") == 0)
		rrr(ps);
	else
		return (0);
	return (1);
}

int	exec_op(t_ps *ps, char *line)
{
	if (exec_swap_push(ps, line))
		return (1);
	if (exec_rotate(ps, line))
		return (1);
	return (0);
}

int	is_stack_sorted(t_stack *a)
{
	t_node	*cur;

	cur = a->top;
	while (cur && cur->next)
	{
		if (cur->value > cur->next->value)
			return (0);
		cur = cur->next;
	}
	return (1);
}
