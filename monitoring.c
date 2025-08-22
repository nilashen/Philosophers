/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 15:41:43 by nashena           #+#    #+#             */
/*   Updated: 2025/08/20 11:43:08 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	philosopher_dead(t_philo *philo, long time_to_die)
{
	pthread_mutex_lock(&philo->data->meal_lock);
	if (get_current_time() - philo->last_meal >= time_to_die
		&& philo->eating == 0)
	{
		pthread_mutex_unlock(&philo->data->meal_lock);
		return (1);
	}
	pthread_mutex_unlock(&philo->data->meal_lock);
	return (0);
}

static int	check_if_all_ate(t_philo *philos)
{
	int	i;
	int	finished_eating;

	i = -1;
	finished_eating = 0;
	if (philos[0].data->must_eat == -1)
		return (0);
	while (++i < philos[0].data->count_philo)
	{
		pthread_mutex_lock(&philos[i].data->meal_lock);
		if (philos[i].meals_eaten >= philos[i].data->must_eat)
			finished_eating++;
		pthread_mutex_unlock(&philos[i].data->meal_lock);
	}
	if (finished_eating == philos[0].data->count_philo)
	{
		pthread_mutex_lock(&philos[0].data->dead_lock);
		philos[0].data->finished = 1;
		pthread_mutex_unlock(&philos[0].data->dead_lock);
		return (1);
	}
	return (0);
}

static int	check_if_dead(t_philo *philos)
{
	int	i;

	i = -1;
	while (++i < philos[0].data->count_philo)
	{
		if (philosopher_dead(&philos[i], philos[i].data->time_to_die))
		{
			print_message("died", &philos[i], philos[i].id);
			pthread_mutex_lock(&philos[0].data->dead_lock);
			philos[0].data->dead = 1;
			pthread_mutex_unlock(&philos[0].data->dead_lock);
			return (1);
		}
	}
	return (0);
}
void	*monitor(void *pointer)
{
	ft_printf("Monitor started\n");
	t_philo	*philos;

	philos = (t_philo *)pointer;
	while (1)
	{
		if (check_if_dead(philos) == 1 || check_if_all_ate(philos) == 1)
			break ;
	}
	return (NULL);
}
