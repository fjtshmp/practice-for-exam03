/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shfujita <shfujita@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 14:56:45 by shfujita          #+#    #+#             */
/*   Updated: 2025/11/03 17:09:21 by shfujita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	print_err(const char *msg)
{
	size_t	len;

	len = 0;
	while (msg[len])
		len++;
	write(2, "Error: ", 7);
	write(2, msg, len);
	write(2, "\n", 1);
	return (1);
}

static int	is_digit_str(const char *str)
{
	int	i;

	if (!str || !str[0])
	{
		print_err("usage");
		return (-1);
	}
	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (0);
}

static int	arg_to_long(const char *arg, long *res)
{
	long	value;
	int		digit;
	int		i;

	value = 0;
	digit = 0;
	i = 0;
	while (arg[i])
	{
		digit = arg[i] - '0';
		if (value > (LONG_MAX - digit) / 10)
		{
			print_err("usage");
			return (-1);
		}
		value = value * 10 + digit;
		i++;
	}
	*res = value;
	return (0);
}

static int	set_arg(int i, long value, t_env *env)
{
	if (value < 1 || value > INT_MAX)
	{
		print_err("usage");
		return (-1);
	}
	if (i == 1)
		env->args.n = (int)value;
	if (i == 2)
		env->args.t_die = (t_msec)value;
	if (i == 3)
		env->args.t_eat = (t_msec)value;
	if (i == 4)
		env->args.t_sleep = (t_msec)value;
	if (i == 5)
		env->args.must_eat = (int)value;
	return (0);
}

int	parse_args(int argc, char **argv, t_env *env)
{
	long	value;
	int		i;

	if (argc < 5 || argc > 6)
		return (print_err("usage"));
	i = 1;
	while (i < argc)
	{
		if (is_digit_str(argv[i]) == -1)
			return (1);
		if (arg_to_long(argv[i], &value) == -1)
			return (1);
		if (set_arg(i, value, env) == -1)
			return (1);
		i++;
	}
	return (0);
}
