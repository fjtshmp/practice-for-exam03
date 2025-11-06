/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:17:34 by shfujita          #+#    #+#             */
/*   Updated: 2025/11/06 13:47:55 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_forks(t_env *env)
{
	int	i;

	i = 0;
	while (i < env->args.n)
	{
		if (pthread_mutex_init(&env->forks[i], NULL) != 0)
		{
			destroy_forks(env, i);
			return (print_err("pthread_mutex_init(fork)"));
		}
		i++;
	}
	return (0);
}

static int	init_monitor_mutexes(t_env *env)
{
	int	i;

	if (pthread_mutex_init(&env->monitor.mtx_state, NULL) != 0)
		return (print_err("pthread_mutex_init(state)"));
	if (pthread_mutex_init(&env->monitor.mtx_print, NULL) != 0)
	{
		pthread_mutex_destroy(&env->monitor.mtx_state);
		return (print_err("pthread_mutex_init(print)"));
	}
	i = 0;
	while (i < env->args.n)
	{
		if (pthread_mutex_init(&env->monitor.mtx_meal[i], NULL) != 0)
		{
			destroy_monitor_mutexes(env, i);
			return (print_err("pthread_mutex_init(meal)"));
		}
		i++;
	}
	return (0);
}

static void	init_philos(t_env *env)
{
	int	i;

	i = 0;
	while (i < env->args.n)
	{
		env->philo[i].id = i + 1;
		env->philo[i].left = i;
		env->philo[i].right = (i + 1) % env->args.n;
		env->philo[i].count_eaten = 0;
		env->philo[i].last_meal_ms = env->start_ms;
		env->philo[i].env = env;
		i++;
	}
}

int	init_env(t_env *env)
{
	env->monitor.is_dead = 0;
	env->monitor.all_satisfied = 0;
	env->monitor.finished_count = 0;
	if (init_forks(env) != 0)
		return (1);
	if (init_monitor_mutexes(env) != 0)
	{
		destroy_forks(env, env->args.n);
		return (1);
	}
	env->start_ms = get_now_ms();
	init_philos(env);
	return (0);
}
