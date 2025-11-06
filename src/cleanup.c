/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:21:18 by shfujita          #+#    #+#             */
/*   Updated: 2025/11/06 13:45:19 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	destroy_all_forks(t_env *e)
{
	int	i;

	i = 0;
	while (i < e->args.n)
	{
		pthread_mutex_destroy(&e->forks[i]);
		i++;
	}
}

static void	destroy_all_monitor_mutexes(t_env *env)
{
	int	i;

	i = 0;
	while (i < env->args.n)
	{
		pthread_mutex_destroy(&env->monitor.mtx_meal[i]);
		i++;
	}
	pthread_mutex_destroy(&env->monitor.mtx_print);
	pthread_mutex_destroy(&env->monitor.mtx_state);
}

void	cleanup_all(t_env *env)
{
	destroy_all_forks(env);
	destroy_all_monitor_mutexes(env);
}

void	destroy_forks(t_env *e, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_mutex_destroy(&e->forks[i]);
		i++;
	}
}

void	destroy_monitor_mutexes(t_env *e, int meal_inited)
{
	int	i;

	if (meal_inited > 0)
	{
		i = 0;
		while (i < meal_inited)
		{
			pthread_mutex_destroy(&e->monitor.mtx_meal[i]);
			i++;
		}
	}
	pthread_mutex_destroy(&e->monitor.mtx_print);
	pthread_mutex_destroy(&e->monitor.mtx_state);
}
