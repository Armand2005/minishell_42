/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asautier <asautier@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/22 18:45:04 by asautier          #+#    #+#             */
/*   Updated: 2026/06/01 17:29:06 by asautier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_token	*new_token(char *value, t_token_type type)
{
	t_token *new;

	new = malloc(sizeof(t_token));
	if (!new)
		return (NULL);
	new->value = value;
	new->type = type;
	new->next = NULL;
	return (new);
}

void	add_token(t_token **t_list, t_token *new)
{
	t_token	*temp;

	if (!(*t_list))
		*t_list = new;
	else
	{
		temp = *t_list;
		while (temp->next)
			temp = temp->next;
		temp->next = new;
	}
}

void	destroy_tokens(t_token **t_list)
{
	t_token	*temp;
	
	temp = NULL;
	while (*t_list)
	{
		temp = (*t_list)->next;
		free(*t_list);
		*t_list = temp;
	}
}
