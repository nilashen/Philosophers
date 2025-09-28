/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 19:56:55 by nashena           #+#    #+#             */
/*   Updated: 2025/09/28 13:32:07 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_data data;
	t_philo *philos;
	pthread_mutex_t *forks;
	pthread_t monitor_thread;
	int i;

	if (check_args(argc, argv) == 1)
		return (1);
	if (init_data(&data, argc, argv))
		return (1);
	philos = malloc(sizeof(t_philo) * data.count_philo);
	forks = malloc(sizeof(pthread_mutex_t) * data.count_philo);
	if (!philos || !forks)
		return (1);
	init_forks(forks, data.count_philo);
	init_philos(&philos, &data);
	if (pthread_create(&monitor_thread, NULL, &monitor, philos) != 0)
		return (1);
	i = -1;
	pthread_join(monitor_thread, NULL);
	i = -1;
	while (++i < data.count_philo)
		pthread_join(philos[i].thread, NULL);
	destroy_all(&data, forks, philos);
	return (0);
}