/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lifecycle.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 13:23:12 by nashena           #+#    #+#             */
/*   Updated: 2025/08/19 19:17:37 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	hold_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(&philo->forks[philo->right_fork]);
		print_message("has taken a fork", philo, philo->id);
		pthread_mutex_lock(&philo->forks[philo->left_fork]);
		print_message("has taken a fork", philo, philo->id);
	}
	else
	{
		pthread_mutex_lock(&philo->forks[philo->left_fork]);
		print_message("has taken a fork", philo, philo->id);
		pthread_mutex_lock(&philo->forks[philo->right_fork]);
		print_message("has taken a fork", philo, philo->id);
	}
}

static void	eating(t_philo *philo)
{
	hold_forks(philo);
	philo->eating = 1;
	print_message("is eating", philo, philo->id);
	pthread_mutex_lock(&philo->data->meal_lock);
	philo->last_meal = get_current_time();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->data->meal_lock);
	ft_usleep(philo->data->time_to_eat);
	philo->eating = 0;
	pthread_mutex_unlock(&philo->forks[philo->left_fork]);
	pthread_mutex_unlock(&philo->forks[philo->right_fork]);
}

void	*philo_lifecycle(void *philosopher)
{
	t_philo	*philo;

	philo = (t_philo *)philosopher;
	if (philo->data->count_philo == 1)
	{
		print_message("is hold a fork", philo, philo->id);
		ft_usleep(philo->data->time_to_die);
		print_message("died", philo, philo->id);
		return (NULL);
	}
	if (philo->id % 2 == 0)
		ft_usleep(1);
	while (1)
	{
		pthread_mutex_lock(&philo->data->dead_lock);
		if (philo->data->dead)
		{
			pthread_mutex_unlock(&philo->data->dead_lock);
			break ;
		}
		pthread_mutex_unlock(&philo->data->dead_lock);
		eating(philo);
		print_message("is sleeping", philo, philo->id);
		ft_usleep(philo->data->time_to_sleep);
		print_message("is thinking", philo, philo->id);
	}
	return (NULL);
}
