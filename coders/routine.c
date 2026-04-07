/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhanji <mkhanji@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 20:10:19 by mkhanji           #+#    #+#             */
/*   Updated: 2026/04/07 15:20:57 by mkhanji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders.h"

void	*routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	while (!coder->data->stop)
	{
		// 1. TAKE DONGLES (we'll implement later)

		// 2. COMPILING
		printf("%ld %d is compiling\n", get_time(), coder->id);
		usleep(coder->data->time_to_compile * 1000);
		coder->last_compile = get_time();
		coder->compile_count++;
		take_dongles(coder);
		printf("%ld %d is compiling\n", get_time(), coder->id);
		usleep(coder->data->time_to_compile * 1000);
		release_dongles(coder);
		printf("%ld %d is debugging\n", get_time(), coder->id);
		usleep(coder->data->time_to_debug * 1000);
		printf("%ld %d is refactoring\n", get_time(), coder->id);
		usleep(coder->data->time_to_refactor * 1000);
	}
	return (NULL);
}

0