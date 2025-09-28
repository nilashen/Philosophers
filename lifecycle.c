/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lifecycle.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 13:23:12 by nashena           #+#    #+#             */
/*   Updated: 2025/09/28 17:41:55 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	hold_forks(t_philo *philo)
{
	if (philo->id % 2 == 1)
	{
		pthread_mutex_lock(&philo->data->forks[philo->left_fork]);
		print_message(philo, "has taken a fork");
		if (philo->data->count_philo == 1)
		{
			ft_usleep(philo->data->time_to_die);
			pthread_mutex_unlock(&philo->data->forks[philo->left_fork]);
			return ;
		}
		pthread_mutex_lock(&philo->data->forks[philo->right_fork]);
		print_message(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(&philo->data->forks[philo->right_fork]);
		print_message(philo, "has taken a fork");
		pthread_mutex_lock(&philo->data->forks[philo->left_fork]);
		print_message(philo, "has taken a fork");
	}
}

static int	eating(t_philo *philo)
{
	hold_forks(philo);
	if (philo->data->count_philo == 1)
		return (0);
	pthread_mutex_lock(&philo->data->meal_lock);
	if (philo->data->must_eat != -1 && philo->meals_eaten >= philo->data->must_eat)
	{
		pthread_mutex_unlock(&philo->data->meal_lock);
		pthread_mutex_unlock(&philo->data->forks[philo->left_fork]);
		pthread_mutex_unlock(&philo->data->forks[philo->right_fork]);
		return (0);
	}
	philo->eating = 1;
	philo->last_meal = get_current_time();
	pthread_mutex_lock(&philo->data->meal_lock);
	print_message(philo, "is eating");
	ft_usleep(philo->data->time_to_eat);
	pthread_mutex_unlock(&philo->data->meal_lock);
	ft_usleep(philo->data->time_to_eat);
	pthread_mutex_lock(&philo->data->meal_lock);
	philo->eating = 0;
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->data->meal_lock);
	pthread_mutex_unlock(&philo->forks[philo->left_fork]);
	pthread_mutex_unlock(&philo->forks[philo->right_fork]);
	return (1);
}
static void	philo_sleep(t_philo *philo)
{
	print_message(philo, "is sleeping");
	ft_usleep(philo->data->time_to_sleep);
}

static void	think(t_philo *philo)
{
	print_message(philo, "is thinking");
	if (philo->data->count_philo % 2 == 1)
		ft_usleep(philo->data->time_to_eat / 2);
}
void	*philo_lifecycle(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		ft_usleep(philo->data->time_to_eat / 2);
	
	while (1)
	{
		pthread_mutex_lock(&philo->data->dead_lock);
		if (philo->data->dead)
		{
			pthread_mutex_unlock(&philo->data->dead_lock);
			break ;
		}
		pthread_mutex_unlock(&philo->data->dead_lock);
		
		pthread_mutex_lock(&philo->data->meal_lock);
		if (philo->data->must_eat != -1 && philo->meals_eaten >= philo->data->must_eat)
		{
			pthread_mutex_unlock(&philo->data->meal_lock);
			break ;
		}
		pthread_mutex_unlock(&philo->data->meal_lock);
		
		if (!eating(philo))
			break ;
		
		if (philo->data->count_philo == 1)
			break ;
		
		philo_sleep(philo);
		think(philo);
	}
	return (NULL);
}
