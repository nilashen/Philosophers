/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 15:41:43 by nashena           #+#    #+#             */
/*   Updated: 2025/09/28 18:36:44 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_if_all_ate(t_philo *philos, t_data *data)
{
	int	i;
	int	finished_count;

	if (data->must_eat == -1)
		return (0);
		
	finished_count = 0;
	i = 0;
	while (i < data->count_philo)
	{
		pthread_mutex_lock(&data->meal_lock);
		if (philos[i].meals_eaten >= data->must_eat)
			finished_count++;
		pthread_mutex_unlock(&data->meal_lock);
		i++;
	}
	if (finished_count == data->count_philo)
	{
		pthread_mutex_lock(&data->dead_lock);
		data->dead = 1;
		pthread_mutex_unlock(&data->dead_lock);
		return (1);
	}
	return (0);
}

static int	check_if_dead(t_philo *philos, t_data *data)
{
	int			i;
	long long	time_since_meal;

	i = 0;
	while (i < data->count_philo)
	{
		pthread_mutex_lock(&data->meal_lock);
		time_since_meal = get_current_time() - philos[i].last_meal;
		if (time_since_meal >= data->time_to_die && !philos[i].eating)
		{
			pthread_mutex_unlock(&data->meal_lock);
			pthread_mutex_lock(&data->dead_lock);
			data->dead = 1;
			pthread_mutex_unlock(&data->dead_lock);
			pthread_mutex_lock(&data->write_lock);
			printf("%lld %d died\n", get_current_time() - data->start_time, philos[i].id);
			pthread_mutex_unlock(&data->write_lock);
			return (1);
		}
		pthread_mutex_unlock(&data->meal_lock);
		i++;
	}
	return (0);
}
void	*monitor(void *arg)
{
	t_philo	*philos;

	philos = (t_philo *)arg;
	while (1)
	{
		if (check_if_dead(philos, philos->data))
			break ;
		if (check_if_all_ate(philos, philos->data))
			break ;
		usleep(1000);
	}
	return (NULL);
}
