/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkim2 <mkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/23 18:39:33 by mkim2             #+#    #+#             */
/*   Updated: 2026/08/23 18:39:34 by mkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	parse_one(char *str, long *out)
{
	if (ft_atol(str, out) != 0 || *out <= 0)
		return (1);
	return (0);
}

static int	parse_times(char **av, t_data *data)
{
	long	*times[3];
	int		i;

	times[0] = &data->time_to_die;
	times[1] = &data->time_to_eat;
	times[2] = &data->time_to_sleep;
	i = 0;
	while (i < 3)
	{
		if (parse_one(av[2 + i], times[i]) != 0)
			return (1);
		i++;
	}
	return (0);
}

static int	check_args(int ac, char **av)
{
	int	i;

	if (ac != 5 && ac != 6)
		return (1);
	i = 1;
	while (i < ac)
	{
		if (is_valid_number(av[i]) == 0)
			return (1);
		i++;
	}
	return (0);
}

int	parse_args(int ac, char **av, t_data *data)
{
	long	tmp;

	if (check_args(ac, av) != 0)
		return (1);
	if (parse_one(av[1], &tmp) != 0)
		return (1);
	data->num_philos = (int)tmp;
	if (parse_times(av, data) != 0)
		return (1);
	data->must_eat_count = -1;
	if (ac == 6)
	{
		if (parse_one(av[5], &tmp) != 0)
			return (1);
		data->must_eat_count = (int)tmp;
	}
	return (0);
}
