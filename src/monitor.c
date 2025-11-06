/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:19:49 by shfujita          #+#    #+#             */
/*   Updated: 2025/11/06 13:52:23 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_and_handle_death(t_env *env, int i, t_msec now)
{
	t_msec	last;

	pthread_mutex_lock(&env->monitor.mtx_meal[i]);
	last = env->philo[i].last_meal_ms;
	pthread_mutex_unlock(&env->monitor.mtx_meal[i]);
	if (now - last > env->args.t_die)
	{
		pthread_mutex_lock(&env->monitor.mtx_state);
		if (!env->monitor.is_dead && !env->monitor.all_satisfied)
		{
			env->monitor.is_dead = 1;
			pthread_mutex_unlock(&env->monitor.mtx_state);
			log_dead(&env->philo[i]);
			return (1);
		}
		pthread_mutex_unlock(&env->monitor.mtx_state);
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_env	*env;
	int		i;

	env = (t_env *)arg;
	while (1)
	{
		pthread_mutex_lock(&env->monitor.mtx_state);
		if (env->monitor.is_dead || env->monitor.all_satisfied)
		{
			pthread_mutex_unlock(&env->monitor.mtx_state);
			break ;
		}
		pthread_mutex_unlock(&env->monitor.mtx_state);
		i = 0;
		while (i < env->args.n)
		{
			if (check_and_handle_death(env, i, get_now_ms()))
				return (0);
			i++;
		}
		usleep(500);
	}
	return (0);
}
