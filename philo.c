/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 19:56:55 by nashena           #+#    #+#             */
/*   Updated: 2025/08/18 15:12:30 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_data			data;
	t_philo			*philos;
	pthread_mutex_t	*forks;
	
	if (check_args(argc, argv) == 1)
		return (1);
	init_data(&data, argv);
	philos = malloc(sizeof(t_philo) * data.count_philo);
	forks = malloc(sizeof(pthread_mutex_t) * data.count_philo);
	if (!philos || !forks)
		return (1);
	init_forks(forks, data.count_philo);
	init_philos(philos, &data, forks, argv);
	return (0);
}