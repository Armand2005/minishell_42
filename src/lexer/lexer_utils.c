/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asautier <asautier@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/01 15:07:17 by asautier          #+#    #+#             */
/*   Updated: 2026/06/25 19:05:19 by asautier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	is_operator(t_lexer *lexer)
{
	switch (lexer->i_val)
	{
		case '|':
			return (1);
		case '<':
			return (1);
		case '>':
			return (1);
	}
	return (0);
}

int	is_space(t_lexer *lexer)
{
	if ((lexer->i_val >= 9 && lexer->i_val <= 13) || lexer->i_val == 32)
		return (1);
	return (0);
}

void	handle_operator(t_lexer *lexer)
{
	switch (lexer->i_val)
	{
		case '|':
			add_token(&(lexer->tokens), new_token("|", PIPE));
			break;
		case '<':
			if (lexer->line[lexer->index + 1] == '<')
			{
				add_token(&(lexer->tokens), new_token("<<", HEREDOC));
				lexer->index++;
			}
			else
				add_token(&(lexer->tokens), new_token("<", REDIR_IN));
			break;
		case '>':
			if (lexer->line[lexer->index + 1] == '>')
			{
				add_token(&(lexer->tokens), new_token(">>", APPEND));
				lexer->index++;
			}
			else
				add_token(&(lexer->tokens), new_token(">", REDIR_OUT));
			break;
	}
	lexer->index++;
}

void	handle_word(t_lexer *lexer)
{
	int	start;
	char	*word;

	start = lexer->index;
	while (lexer->line[lexer->index])
	{
		update_lex_state(lexer);
		if (lexer->state == GENERAL)
		{
			if (is_space(lexer) || is_operator(lexer))
				break;
		}
		lexer->index++;
		lexer->i_val = lexer->line[lexer->index];
	}
	word = ft_substr(lexer->line, start, lexer->index - start);
	add_token(&(lexer->tokens), new_token(word, WORD));
	
}
