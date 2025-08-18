/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 19:56:50 by nashena           #+#    #+#             */
/*   Updated: 2025/08/18 11:30:42 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H
/* PROJECT INCLUDES */
# include "library/libutils.h"
/* LIBRARY INCLUDES */
# include <pthread.h>

typedef struct s_data
{
	int				count_philo;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat;
	long			start_time;
	int				dead;
	int				finished;
	pthread_mutex_t	dead_lock;
	pthread_mutex_t	meal_lock;
	pthread_mutex_t	write_lock;
}	t_data;

int		check_args(int argc, char **argv);
void	init_data(t_data *data, char **argv);
#endif