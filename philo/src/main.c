/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkim2 <mkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 15:28:39 by mkim2             #+#    #+#             */
/*   Updated: 2026/06/26 16:00:47 by mkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	t_data	data;

	if (parse_args(ac, av, &data) != 0)
		return (1);
	if (init_data(&data) != 0)
		return (1);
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
