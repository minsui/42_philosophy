/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkim2 <mkim2@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/23 18:40:09 by mkim2             #+#    #+#             */
/*   Updated: 2026/08/23 18:40:10 by mkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	is_valid_number(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '\0')
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int	ft_atol(char *str, long *out)
{
	long	result;
	int		i;
	int		digit;

	result = 0;
	i = 0;
	while (str[i])
	{
		digit = str[i] - '0';
		if (result > (LONG_MAX - digit) / 10)
			return (1);
		result = result * 10 + digit;
		i++;
	}
	*out = result;
	return (0);
}
