/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkim2 <mkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/23 18:39:45 by mkim2             #+#    #+#             */
/*   Updated: 2026/08/23 18:39:46 by mkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	ft_think(t_philo *philo)
{
	print_status(philo, "is thinking");
}

static void	start_delay(t_philo *philo)
{
	if (philo->id % 2 == 0)
		usleep(1000);
}

static int	philo_done(t_philo *philo)
{
	int	done;

	if (philo->data->must_eat_count < 0)
		return (0);
	pthread_mutex_lock(&philo->meal_mutex);
	done = (philo->meals_eaten >= philo->data->must_eat_count);
	pthread_mutex_unlock(&philo->meal_mutex);
	return (done);
}

static void	single_philo(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->forks[philo->right_fork]);
	print_status(philo, "has taken a fork");
	while (get_stop(philo->data) == 0)
		usleep(500);
	pthread_mutex_unlock(&philo->data->forks[philo->right_fork]);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->data->num_philos == 1)
	{
		single_philo(philo);
		return (NULL);
	}
	start_delay(philo);
	while (get_stop(philo->data) == 0 && philo_done(philo) == 0)
	{
		take_forks(philo);
		ft_eat(philo);
		ft_sleep(philo);
		ft_think(philo);
	}
	return (NULL);
}
