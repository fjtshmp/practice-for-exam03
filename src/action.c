/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 20:23:43 by shfujita          #+#    #+#             */
/*   Updated: 2025/11/06 19:42:19 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	set_order(t_philo *philo, int *first, int *second)
{
	if (philo->left < philo->right)
	{
		*first = philo->left;
		*second = philo->right;
	}
	else
	{
		*first = philo->right;
		*second = philo->left;
	}
}

int	take_forks(t_philo *philo)
{
	int	first;
	int	second;

	set_order(philo, &first, &second);
	pthread_mutex_lock(&philo->env->forks[first]);
	if (print_log(philo, "has taken a fork") == -1)
	{
		pthread_mutex_unlock(&philo->env->forks[first]);
		return (0);
	}
	pthread_mutex_lock(&philo->env->forks[second]);
	if (print_log(philo, "has taken a fork") == -1)
	{
		pthread_mutex_unlock(&philo->env->forks[second]);
		pthread_mutex_unlock(&philo->env->forks[first]);
		return (0);
	}
	return (1);
}

void	put_forks(t_philo *philo)
{
	int	a;
	int	b;

	a = philo->left;
	b = philo->right;
	pthread_mutex_unlock(&philo->env->forks[a]);
	if (a != b)
		pthread_mutex_unlock(&philo->env->forks[b]);
}

void	do_eat(t_philo *philo)
{
	t_env	*env;

	env = philo->env;
	pthread_mutex_lock(&env->monitor.mtx_meal[philo->id - 1]);
	philo->last_meal_ms = get_now_ms();
	pthread_mutex_unlock(&env->monitor.mtx_meal[philo->id - 1]);
	(void)print_log(philo, "is eating");
	smart_sleep(env, env->args.t_eat);
	philo->count_eaten += 1;
	if (env->args.must_eat > 0 && philo->count_eaten == env->args.must_eat)
	{
		pthread_mutex_lock(&env->monitor.mtx_state);
		env->monitor.finished_count += 1;
		if (env->monitor.finished_count == env->args.n)
			env->monitor.all_satisfied = 1;
		pthread_mutex_unlock(&env->monitor.mtx_state);
	}
}
