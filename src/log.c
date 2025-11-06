/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:18:54 by shfujita          #+#    #+#             */
/*   Updated: 2025/11/06 18:30:43 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	is_stopped(t_env *env)
{
	return (env->monitor.is_dead || env->monitor.all_satisfied);
}

int	print_log(t_philo *philo, const char *msg)
{
	t_env	*env;
	t_msec	ts;

	env = philo->env;
	pthread_mutex_lock(&env->monitor.mtx_state);
	if (is_stopped(env))
	{
		pthread_mutex_unlock(&env->monitor.mtx_state);
		return (-1);
	}
	pthread_mutex_unlock(&env->monitor.mtx_state);
	ts = get_now_ms() - env->start_ms;
	pthread_mutex_lock(&env->monitor.mtx_print);
	pthread_mutex_lock(&env->monitor.mtx_state);
	if (is_stopped(env))
	{
		pthread_mutex_unlock(&env->monitor.mtx_state);
		pthread_mutex_unlock(&env->monitor.mtx_print);
		return (-1);
	}
	pthread_mutex_unlock(&env->monitor.mtx_state);
	printf("%ld %d %s\n", (long)ts, philo->id, msg);
	pthread_mutex_unlock(&env->monitor.mtx_print);
	return (0);
}

void	log_dead(t_philo *philo)
{
	t_env	*env;
	t_msec	ts;

	env = philo->env;
	ts = get_now_ms() - env->start_ms;
	pthread_mutex_lock(&env->monitor.mtx_print);
	printf("%ld %d died\n", (long)ts, philo->id);
	pthread_mutex_unlock(&env->monitor.mtx_print);
}
