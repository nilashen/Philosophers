/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 19:56:50 by nashena           #+#    #+#             */
/*   Updated: 2025/08/27 11:23:06 by nashena          ###   ########.fr       */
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
	pthread_mutex_t	*forks;
}					t_data;

typedef struct s_philo
{
	pthread_t		thread;
	t_data			*data;
	int				id;
	int				eating;
	int				meals_eaten;
	long			last_meal;
	int				left_fork;
	int				right_fork;
}					t_philo;

/* FUNCTION PROTOTYPES */
int					check_args(int argc, char **argv);
int					init_data(t_data *data, int argc, char **argv);
long				get_current_time(void);
void				init_philos(t_philo *philos, t_data *data,
						pthread_mutex_t *forks, char **argv);
void				init_forks(pthread_mutex_t *forks, int philo_num);
void				*monitor(void *pointer);
void				print_message(char *str, t_philo *philo, int id);
void				*philo_lifecycle(void *philosopher);
int					ft_usleep(long long time);
void				destroy_all(t_data *data, pthread_mutex_t *forks,
						t_philo *philos);
#endif