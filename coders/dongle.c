/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhanji <mkhanji@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/05 15:07:58 by mkhanji           #+#    #+#             */
/*   Updated: 2026/04/05 15:10:12 by mkhanji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders.h"

void	take_dongles(t_coder *coder)
{
	t_data	*data;
	int 	left;
	int 	right;
	
	data = coder->data;
	left = coder->id - 1;
	right = coder->id % data->num_coders;
	if(coder->id %2 == 0)
	{
		pthread_mutex_lock(&data->dongles[left].mutex);
		printf("%ld %d has taken a dongle\n", get_time(), coder->id);
		pthread_mutex_lock(&data->dongles[right].mutex);
		printf("%ld %d has taken a dongle\n", get_time(), coder->id);
	}
	else
	{
		pthread_mutex_lock(&data->dongles[right].mutex);
		printf("%ld %d has taken a dongle\n", get_time(), coder->id);

		pthread_mutex_lock(&data->dongles[left].mutex);
		printf("%ld %d has taken a dongle\n", get_time(), coder->id);
	}
}

void	release_dongles(t_coder *coder)
{
	t_data	*data;
	int		left;
	int		right;

	data = coder->data;
	left = coder->id - 1;
	right = coder->id % data->num_coders;

	pthread_mutex_unlock(&data->dongles[left].mutex);
	pthread_mutex_unlock(&data->dongles[right].mutex);
}
