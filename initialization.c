/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialization.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 11:23:59 by nashena           #+#    #+#             */
/*   Updated: 2025/08/27 11:39:33 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_data(t_data *data, int argc, char **argv)
{
	int	i;
	
	data->count_philo = ft_atoi(argv[1]);
	data->time_to_die = ft_atoi(argv[2]);
	data->time_to_eat = ft_atoi(argv[3]);
	data->time_to_sleep = ft_atoi(argv[4]);
	data->must_eat = -1;
	if (argc == 6)
		data->must_eat = ft_atoi(argv[5]);
	data->dead = 0;
	data->finished = 0;
	data->forks = malloc(sizeof(pthread_mutex_t) * data->count_philo);
	if (!data->forks)
		return (1);
	i = 0;
	while (i < data->count_philo)
	{
		if (pthread_mutex_init(&data->forks[i], NULL))
		{
			while (--i >= 0)
				pthread_mutex_destroy(&data->forks[i]);
			free(data->forks);
			return (1);
		}
		i++;
	}
	if (pthread_mutex_init(&data->dead_lock, NULL) ||
	pthread_mutex_init(&data->meal_lock, NULL) ||
	pthread_mutex_init(&data->write_lock, NULL))
		return(1);
	return(0);
}
int	init_philos(t_philo **philos, t_data *data)
{
	int	i;
	
	*philos = malloc(sizeof(t_philo) * data->count_philo);
	if (!*philos)
		return (1);
	i = 0;
	while (i < data->count_philo)
	{
		(*philos)[i].id = i + 1;
		(*philos)[i].eating = 0;
		(*philos)[i].meals_eaten = 0;
		(*philos)[i].left_fork = i;
		(*philos)[i].right_fork = (i + 1) % data->count_philo;
		(*philos)[i].last_meal = 0;
		(*philos)[i].data = data;
		i++;
	}
	return (0);
}

void	init_forks(pthread_mutex_t *forks, int philo_num)
{
	int	i;

	i = -1;
	while (++i < philo_num)
		pthread_mutex_init(&forks[i], NULL);
}
