/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhanji <mkhanji@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 19:09:04 by mkhanji           #+#    #+#             */
/*   Updated: 2026/04/05 13:47:56 by mkhanji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coders.h"

int is_positive(char *str)
{
    int i;

    if (!str || str[0] == '\0')
        return (0);
    i = 0;
    while (str[i])
    {
        if (str[i] < '0' || str[i] > '9')
            return (0);
        i++;
    }
    return (1);
}

int get_scheduler(char *str)
{
    if (!str)
        return (-1);
    if (ft_strcmp(str, "fifo") == 0)
        return (0);
    if (ft_strcmp(str, "edf") == 0)
        return (1);
    return (-1);
}

int init_data(t_data *data, char **argv)
{
    int i;

    data->num_coders = ft_atoi(argv[1]);
    data->time_to_burnout = ft_atoi(argv[2]);
    data->time_to_compile = ft_atoi(argv[3]);
    data->time_to_debug = ft_atoi(argv[4]);
    data->time_to_refactor = ft_atoi(argv[5]);
    data->required_compiles = ft_atoi(argv[6]);
    data->cooldown = ft_atoi(argv[7]);
    data->stop = get_scheduler(argv[8]);
    data->coders = malloc(sizeof(t_coder) * data->num_coders);
    data->dongles = malloc(sizeof(t_dongle) * data->num_coders);
    if (!data->coders || !data->dongles)
        return (1);
    pthread_mutex_init(&data->print_mutex, NULL);
    pthread_mutex_init(&data->stop_mutex, NULL);
    i = 0;
    while (i < data->num_coders)
    {
        pthread_mutex_init(&data->dongles[i].mutex, NULL);
        data->dongles[i].available_time = 0;

        data->coders[i].id = i + 1;
        data->coders[i].compile_count = 0;
        data->coders[i].last_compile = 0;
        data->coders[i].data = data;
        i++;
    }
    return (0);
}
