/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 19:56:50 by nashena           #+#    #+#             */
/*   Updated: 2025/10/04 13:23:48 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H
/* PROJECT INCLUDES */
# include "library/libutils.h"


/* LIBRARY INCLUDES */
# include <pthread.h>
# include <sys/time.h>

/* DATA STRUCTURES */
typedef struct s_data
{
	int				count_philo;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				must_eat;
	long long			start_time;
	int				dead;
	int				finished;
	pthread_mutex_t	*forks;
	pthread_mutex_t	write_lock;
	pthread_mutex_t	dead_lock;
	pthread_mutex_t	meal_lock;
}					t_data;

typedef struct s_philo
{
	pthread_t		thread;
	t_data			*data;
	int				id;
	int				eating;
	int				meals_eaten;
	long long			last_meal;
	int				left_fork;
	int				right_fork;
}					t_philo;

/* FUNCTION PROTOTYPES */
int					check_args(int argc, char **argv);
int					init_data(t_data *data, int argc, char **argv);
long long			get_current_time(void);
int					init_philos(t_philo **philos, t_data *data);
void				*monitor(void *arg);
void				print_message(t_philo *philo, char *status);
void				*philo_lifecycle(void *arg);
void				ft_usleep(long long time);
void				destroy_all(t_philo *philos, t_data *data);
int					check_if_dead(t_philo *philos, t_data *data);
int					check_if_all_ate(t_philo *philos, t_data *data);
#endif