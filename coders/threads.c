/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhanji <mkhanji@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 20:05:13 by mkhanji           #+#    #+#             */
/*   Updated: 2026/04/05 13:49:07 by mkhanji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders.h"

int	init_threads(t_data *data)
{
	int i;

	i = 0;
	while(i < data->num_coders)
	{
		if(pthread_create(&data->coders[i].thread, NULL,
			routine, &data->coders[i] != 0))
		{
			printf("Error: pthread_create failed\n");
			return(1);
		}
		i++;
	}
	return(0);
}
int	wait_threads(t_data *data)
{
	int i;

	i = 0;
	while(i < data->num_coders)
	{
		if(pthread_join(data->coders[i].thread , NULL) != 0)
		{
			printf("Error: pthread_join failed\n");
			return(1);
		}
		i++;
	}
	return(0);
}