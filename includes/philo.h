/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 14:55:51 by shfujita          #+#    #+#             */
/*   Updated: 2025/11/06 13:55:19 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

# define PHILO_MAX 200

typedef long			t_msec;
typedef struct s_env	t_env;

typedef struct s_args
{
	int					n;
	int					must_eat;
	t_msec				t_die;
	t_msec				t_eat;
	t_msec				t_sleep;
}						t_args;

typedef struct s_philo
{
	int					id;
	int					left;
	int					right;

	int					count_eaten;
	t_msec				last_meal_ms;

	pthread_t			thread;

	t_env				*env;

}						t_philo;

typedef struct s_monitor
{
	int					is_dead;

	int					all_satisfied;

	int					finished_count;

	pthread_mutex_t		mtx_state;

	pthread_mutex_t		mtx_print;

	pthread_mutex_t		mtx_meal[PHILO_MAX];
}						t_monitor;

typedef struct s_env
{
	t_args				args;

	pthread_mutex_t		forks[PHILO_MAX];

	t_philo				philo[PHILO_MAX];

	t_msec				start_ms;

	t_monitor			monitor;
}						t_env;

/* parse.c */
int						parse_args(int ac, char **av, t_env *e);
int						print_err(const char *msg);

/* init.c */
int						init_env(t_env *e);

/* time.c */
t_msec					get_now_ms(void);
void					smart_sleep(t_env *e, t_msec ms);
void					initial_sleep(t_philo *philo);

/* log.c */
int						print_log(t_philo *ph, const char *msg);
void					log_dead(t_philo *ph);

/* routine.c */
void					*philo_routine(void *arg);

/* agcion.c*/
int						take_forks(t_philo *phillo);
void					put_forks(t_philo *philo);
void					do_eat(t_philo *philo);
/* monitor.c */
void					*monitor_routine(void *arg);

/* threads.c */
int						start_simulation(t_env *e);
/* create/join threads */

/* cleanup.c */
void					cleanup_all(t_env *e);
void					destroy_forks(t_env *e, int count);
void					destroy_monitor_mutexes(t_env *e, int meal_inited);

#endif
