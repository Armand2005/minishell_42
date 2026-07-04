/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asautier <asautier@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/08 17:36:16 by asautier          #+#    #+#             */
/*   Updated: 2026/06/15 16:55:52 by asautier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	check_pipes(t_token *token_list)
{
	t_token *temp;

	temp = token_list;
	if (temp->type == PIPE)
		return (ft_printf("Error: Pipe at the begining of the line\n"), 0);
	while (temp->next && temp->next->type != END)
	{
		if ((temp->type == PIPE) && (temp->next->type == PIPE))
			return (ft_printf("Error: Two pipes next to eachother\n"), 0);
		temp = temp->next;
	}
	if (temp->type == PIPE)
		return (ft_printf("Error: Pipe at the end of the line\n"), 0);
	return (1);
}

static int	check_word(char *word)
{
	int		i;
	char	quote;

	i = 0;
	quote = 0;
	while (word[i])
	{
		if (quote == 0 && (word[i] == '\'' || word[i] == '"'))
			quote = word[i];
		else if (quote != 0 && word[i] == quote)
			quote = 0;
		i++;
	}
	if (quote != 0)
		return (0);
	return (1);
}

int	check_quotes(t_token *token_list)
{
	t_token *temp;

	temp = token_list;
	while (temp)
	{
		if (temp->type == WORD)
		{
			if (!check_word(temp->value))
				return (ft_printf("Error: Quotes not closed\n"), 0);
		}
		temp = temp->next;
	}
	return (1);
}

int	check_redirect(t_token *token_list)
{
	t_token *temp;

	temp = token_list;
	while (temp)
	{
		if (temp->type == REDIR_IN || temp->type == REDIR_OUT || temp->type == APPEND || temp->type == HEREDOC)
		{
			if (temp->next->type != WORD)
				return (ft_printf("Error: Nothing after redirection\n"), 0);
		}
		temp = temp->next;
	}
	return (1);
}

int	checker(t_token *token_list)
{
	if (!check_pipes(token_list))
		return (0);
	if (!check_quotes(token_list))
		return (0);
	if (!check_redirect(token_list))
		return (0);
	return (1);
}
