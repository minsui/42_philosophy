/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkim2 <mkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/23 18:39:29 by mkim2             #+#    #+#             */
/*   Updated: 2026/08/23 18:39:30 by mkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_death(t_data *data, int i)
{
	long	last_meal;
	long	now;

	pthread_mutex_lock(&data->philos[i].meal_mutex);
	last_meal = data->philos[i].last_meal_time;
	pthread_mutex_unlock(&data->philos[i].meal_mutex);
	now = get_time_ms();
	if (now - last_meal > data->time_to_die)
	{
		pthread_mutex_lock(&data->print_mutex);
		printf("%ld %d died\n", now - data->start_time,
			data->philos[i].id);
		fflush(stdout);
		pthread_mutex_unlock(&data->print_mutex);
		set_stop(data);
		return (1);
	}
	return (0);
}

static int	check_all_ate(t_data *data)
{
	int	i;
	int	done_count;

	if (data->must_eat_count < 0)
		return (0);
	done_count = 0;
	i = 0;
	while (i < data->num_philos)
	{
		pthread_mutex_lock(&data->philos[i].meal_mutex);
		if (data->philos[i].meals_eaten >= data->must_eat_count)
			done_count++;
		pthread_mutex_unlock(&data->philos[i].meal_mutex);
		i++;
	}
	if (done_count == data->num_philos)
	{
		set_stop(data);
		return (1);
	}
	return (0);
}

void	monitor_loop(t_data *data)
{
	int	i;

	while (get_stop(data) == 0)
	{
		i = 0;
		while (i < data->num_philos)
		{
			if (check_death(data, i))
				return ;
			i++;
		}
		if (check_all_ate(data))
			return ;
		usleep(1000);
	}
}
