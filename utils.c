/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 20:04:11 by nashena           #+#    #+#             */
/*   Updated: 2025/09/28 16:28:36 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_args(int argc, char **argv)
{
	int	i;
	int	j;

	if (argc != 5 && argc != 6)
	{
		ft_printf("Usage: ./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]\n");
		return (1);
	}
	i = 0;
	while (++i < argc)
	{
		j = 0;
		if (argv[i][0] == '+')
			j = 1;
		if (argv[i][0] == '-')
		{
			ft_printf("Error: Arguments must be positive integers\n");
			return (1);
		}
		while (argv[i][j])
		{
			if (argv[i][j] < '0' || argv[i][j] > '9')
			{
				ft_printf("Error: Arguments must be numeric\n");
				return (1);
			}
			j++;
		}
		if (ft_atoi(argv[i]) <= 0 && i != 5) 
		{
			ft_printf("Error: Arguments must be greater than zero\n");
			return (1);
		}
	}
	return (0);
}
long	get_current_time(void)
{
	struct timeval	time;

	if (gettimeofday(&time, NULL) == -1)
		write(2, "gettimeofday() error\n", 22);
	return (time.tv_sec * 1000 + time.tv_usec / 1000);
}
void	print_message(t_philo *philo, char *status)
{
	long long	time;

	pthread_mutex_lock(&philo->data->write_lock);
	pthread_mutex_lock(&philo->data->dead_lock);
	time = get_current_time() - philo->data->start_time;
	if (!philo->data->dead)
	{
		time = get_current_time() - philo->data->start_time;
		ft_printf("%lld %d %s\n", time, philo->id, status);
	}
	pthread_mutex_lock(&philo->data->dead_lock);
	pthread_mutex_unlock(&philo->data->write_lock);
}

void	ft_usleep(long long time)
{
	long long	start;

	start = get_current_time();
	while ((get_current_time() - start) < time)
		usleep(500);
}
void	destroy_all(t_philo *philos, t_data *data)
{
	int	i;

	if (data->forks)
	{
		i = 0;
		while (i < data->count_philo)
		{
			pthread_mutex_destroy(&data->forks[i]);
			i++;
		}
		free(data->forks);
	}
	pthread_mutex_destroy(&data->dead_lock);
	pthread_mutex_destroy(&data->meal_lock);
	pthread_mutex_destroy(&data->write_lock);
	if (philos)
		free(philos);
}