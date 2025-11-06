/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:23:57 by shfujita          #+#    #+#             */
/*   Updated: 2025/11/06 16:26:20 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_env	env;

	memset(&env, 0, sizeof(env));
	if (parse_args(argc, argv, &env) != 0)
		return (1);
	if (init_env(&env) != 0)
		return (1);
	if (start_simulation(&env) != 0)
		return (1);
	cleanup_all(&env);
	return (0);
}
