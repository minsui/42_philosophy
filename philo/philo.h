/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkim2 <mkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 14:39:39 by mkim2             #+#    #+#             */
/*   Updated: 2026/08/23 18:41:19 by mkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <sys/time.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <limits.h>

typedef struct s_philo
{
	int				id;
	int				left_fork;
	int				right_fork;
	long			last_meal_time;
	int				meals_eaten;
	pthread_mutex_t	meal_mutex;
	pthread_t		thread;
	struct s_data	*data;
}	t_philo;

typedef struct s_data
{
	int				num_philos;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat_count;
	long			start_time;
	int				stop;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	*forks;
	t_philo			*philos;
}	t_data;

/* parse.c */
int		parse_args(int ac, char **av, t_data *data);

/* utils.c */
int		is_valid_number(char *str);
int		ft_atol(char *str, long *out);

/* utils_time.c */
long	get_time_ms(void);
void	precise_sleep(long duration_ms);

/* init.c */
int		init_data(t_data *data);

/* actions.c */
void	take_forks(t_philo *philo);
void	put_forks(t_philo *philo);
void	ft_eat(t_philo *philo);
void	ft_sleep(t_philo *philo);

/* print.c */
void	print_status(t_philo *philo, char *msg);

/* sync.c */
int		get_stop(t_data *data);
void	set_stop(t_data *data);

/* routine.c */
void	*routine(void *arg);

/* threads.c */
int		create_threads(t_data *data);
void	join_threads(t_data *data);

/* monitor.c */
void	monitor_loop(t_data *data);

/* cleanup.c */
void	cleanup(t_data *data);

#endif