/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkim2 <mkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/23 18:39:25 by mkim2             #+#    #+#             */
/*   Updated: 2026/08/23 18:39:26 by mkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	t_data	data;

	if (parse_args(ac, av, &data) != 0)
	{
		printf("Error: invalid arguments\n");
		return (1);
	}
	if (init_data(&data) != 0)
	{
		printf("Error: initialization failed\n");
		return (1);
	}
	if (create_threads(&data) != 0)
	{
		cleanup(&data);
		return (1);
	}
	monitor_loop(&data);
	join_threads(&data);
	cleanup(&data);
	return (0);
}
