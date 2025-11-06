/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:20:07 by shfujita          #+#    #+#             */
/*   Updated: 2025/11/04 19:25:42 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	join_all_philos(t_env *env)
{
	int	i;

	i = 0;
	while (i < env->args.n)
	{
		pthread_join(env->philo[i].thread, NULL);
		i++;
	}
}

static int	create_philo_threads(t_env *env)
{
	int	i;

	i = 0;
	while (i < env->args.n)
	{
		if (pthread_create(&env->philo[i].thread, NULL, &philo_routine,
				&env->philo[i]) != 0)
		{
			print_err("pthread_create(philo)");
			while (--i >= 0)
				pthread_join(env->philo[i].thread, NULL);
			return (-1);
		}
		i++;
	}
	return (0);
}

static int	create_monitor_thread(pthread_t *monitor, t_env *env)
{
	if (pthread_create(monitor, NULL, &monitor_routine, env) != 0)
	{
		print_err("pthread_create(monitor) failed");
		join_all_philos(env);
		return (-1);
	}
	return (0);
}

int	start_simulation(t_env *env)
{
	pthread_t	monitor;

	if (create_philo_threads(env) == -1)
		return (1);
	if (create_monitor_thread(&monitor, env) == -1)
		return (1);
	join_all_philos(env);
	pthread_join(monitor, NULL);
	return (0);
}
