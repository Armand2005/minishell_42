/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asautier <asautier@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 15:58:12 by asautier          #+#    #+#             */
/*   Updated: 2026/06/15 18:33:52 by asautier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	is_token_redir(t_token *token)
{
	if (token->type == REDIR_IN)
		return (1);
	else if (token->type == HEREDOC)
		return (1);
	else if (token->type == REDIR_OUT)
		return (1);
	else if (token->type == APPEND)
		return (1);
	return (0);
}

t_cmd	*new_cmd(void)
{
	t_cmd *new;

	new = malloc(sizeof(t_cmd));
	if (!new)
		return (NULL);
	new->argv = NULL;
	new->infile = NULL;
	new->outfile = NULL;
	new->append = 0;
	new->next = NULL;
	return (new);
}

void	add_cmd(t_cmd **cmd_list, t_cmd *new)
{
	t_cmd	*temp;

	if (!(*cmd_list))
		*cmd_list = new;
	else
	{
		temp = *cmd_list;
		while (temp->next)
			temp = temp->next;
		temp->next = new;
	}
}

void	free_cmd_content(t_cmd *cmd)
{
	int	i;

	i = 0;
	if (cmd->infile)
		free(cmd->infile);
	if (cmd->outfile)
		free(cmd->outfile);
	if (cmd->argv)
	{
		while (cmd->argv[i])
		{
			free(cmd->argv[i]);
			i++;
		}
		free(cmd->argv);
	}
}

void	destroy_cmd_list(t_cmd **cmd_list)
{
	t_cmd	*temp;
	
	temp = NULL;
	while (*cmd_list)
	{
		free_cmd_content(*cmd_list);
		temp = (*cmd_list)->next;
		free(*cmd_list);
		*cmd_list = temp;
	}
}

