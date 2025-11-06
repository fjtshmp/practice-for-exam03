/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:19:15 by shfujita          #+#    #+#             */
/*   Updated: 2025/11/06 16:18:52 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	run_single_philo(t_philo *philo)
{
	(void)print_log(philo, "is thinking");
	pthread_mutex_lock(&philo->env->forks[philo->left]);
	(void)print_log(philo, "has taken a fork");
	smart_sleep(philo->env, philo->env->args.t_die + 1);
	pthread_mutex_unlock(&philo->env->forks[philo->left]);
}

static int	check_mutex_state(t_philo *philo)
{
	t_env	*env;

	env = philo->env;
	pthread_mutex_lock(&env->monitor.mtx_state);
	if (env->monitor.is_dead || env->monitor.all_satisfied)
	{
		pthread_mutex_unlock(&env->monitor.mtx_state);
		put_forks(philo);
		return (-1);
	}
	pthread_mutex_unlock(&env->monitor.mtx_state);
	return (0);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;
	t_env	*env;

	philo = (t_philo *)arg;
	env = philo->env;
	if (env->args.n == 1)
		return (run_single_philo(philo), NULL);
	initial_sleep(philo);
	while (1)
	{
		if (print_log(philo, "is thinking") == -1)
			break ;
		if (env->args.n % 2)
			usleep(500);
		if (!take_forks(philo))
			break ;
		if (check_mutex_state(philo) == -1)
			break ;
		do_eat(philo);
		put_forks(philo);
		if (print_log(philo, "is sleeping") == -1)
			break ;
		smart_sleep(env, env->args.t_sleep);
	}
	return (0);
}
