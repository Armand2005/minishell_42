/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asautier <asautier@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/01 19:08:07 by asautier          #+#    #+#             */
/*   Updated: 2026/06/01 19:15:16 by asautier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	exit_error(char *error_msg)
{
	ft_printf("%s\n", error_msg);
	//free
	exit(EXIT_FAILURE);
}
