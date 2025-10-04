/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 20:04:11 by nashena           #+#    #+#             */
/*   Updated: 2025/10/04 16:29:49 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	is_valid_arg(char *arg, int index)
{
	int	j;

	j = 0;
	if (arg[0] == '+')
		j = 1;
	if (arg[0] == '-')
	{
		ft_printf("Error: Arguments must be positive integers\n");
		return (0);
	}
	while (arg[j])
	{
		if (arg[j] < '0' || arg[j] > '9')
		{
			ft_printf("Error: Arguments must be numeric\n");
			return (0);
		}
		j++;
	}
	if (ft_atoi(arg) <= 0 && index != 5)
	{
		ft_printf("Error: Arguments must be greater than zero\n");
		return (0);
	}
	return (1);
}

int	check_args(int argc, char **argv)
{
	int	i;

	if (argc != 5 && argc != 6)
	{
		ft_printf("Usage: ./philo number_of_philosophers time_to_die "
			"time_to_eat time_to_sleep "
			"[number_of_times_each_philosopher_must_eat]\n");
		return (1);
	}
	i = 1;
	while (i < argc)
	{
		if (!is_valid_arg(argv[i], i))
			return (1);
		i++;
	}
	return (0);
}

long long	get_current_time(void)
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
	if (!philo->data->dead)
	{
		time = get_current_time() - philo->data->start_time;
		ft_printf("%lld %d %s\n", time, philo->id, status);
	}
	pthread_mutex_unlock(&philo->data->dead_lock);
	pthread_mutex_unlock(&philo->data->write_lock);
}

void	ft_usleep(long long time)
{
	long long	start;

	start = get_current_time();
	while ((get_current_time() - start) < time)
		usleep(500);
}
