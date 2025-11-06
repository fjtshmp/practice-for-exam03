/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:18:27 by shfujita          #+#    #+#             */
/*   Updated: 2025/11/06 13:41:10 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	even_case(t_philo *philo)
{
	t_env	*env;

	env = philo->env;
	if ((philo->id - 1) % 2 != 0)
		smart_sleep(env, env->args.t_eat / 2);
}

static void	odd_case(t_philo *philo)
{
	t_env	*env;
	t_msec	wait_time;

	env = philo->env;
	if ((philo->id - 1) % 2 == 0)
		wait_time = env->args.t_eat / (env->args.n - 1) * (philo->id - 1);
	else
		wait_time = env->args.t_eat / (env->args.n - 1) * ((env->args.n - 1)
				+ (philo->id - 1));
	smart_sleep(env, wait_time);
}

void	initial_sleep(t_philo *philo)
{
	t_env	*env;

	env = philo->env;
	if (env->args.n % 2 == 0)
		even_case(philo);
	else
		odd_case(philo);
}

t_msec	get_now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, 0);
	return ((t_msec)(tv.tv_sec * 1000L + tv.tv_usec / 1000L));
}

void	smart_sleep(t_env *env, t_msec ms)
{
	t_msec	start;
	t_msec	elapsed;

	start = get_now_ms();
	while (1)
	{
		pthread_mutex_lock(&env->monitor.mtx_state);
		if (env->monitor.is_dead || env->monitor.all_satisfied)
		{
			pthread_mutex_unlock(&env->monitor.mtx_state);
			break ;
		}
		pthread_mutex_unlock(&env->monitor.mtx_state);
		elapsed = get_now_ms() - start;
		if (elapsed >= ms)
			break ;
		usleep(500);
	}
}
