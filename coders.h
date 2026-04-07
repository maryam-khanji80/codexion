/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coders.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkhanji <mkhanji@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 18:40:31 by mkhanji           #+#    #+#             */
/*   Updated: 2026/04/05 15:09:49 by mkhanji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef CODERS_H
# define CODERS_H

# include <string.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
#include <pthread.h>

typedef struct s_dongle
{
    pthread_mutex_t mutex;
    long            available_time;
}   t_dongle;
typedef struct s_coder
{
    int             id;
    int             compile_count;
    long            last_compile;
    pthread_t       thread;

    struct s_data   *data;

    t_dongle        *left;
    t_dongle        *right;
}   t_coder;

typedef struct s_data
{
    int             num_coders;
    long            time_to_burnout;
    long            time_to_compile;
    long            time_to_debug;
    long            time_to_refactor;
    int             required_compiles;
    long            cooldown;
    int             stop;

    long            start_time;

    pthread_mutex_t print_mutex;
    pthread_mutex_t stop_mutex;

    t_dongle        *dongles;
    t_coder         *coders;
}   t_data;

int		ft_atoi(const char *nptr);
int 	is_positive(char *str);
int		ft_strcmp(const char *s1, const char *s2);
int 	get_scheduler(char *str);
int		init_data(t_data *data, char **argv);
int		init_threads(t_data *data);
void	*routine(void *arg);
int		wait_threads(t_data *data);
void	take_dongles(t_coder *coder);
void	release_dongles(t_coder *coder);
void	*routine(void *arg);

#endif