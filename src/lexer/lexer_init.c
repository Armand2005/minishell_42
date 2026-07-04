/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asautier <asautier@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/01 14:51:10 by asautier          #+#    #+#             */
/*   Updated: 2026/06/01 19:05:48 by asautier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	init_lex(char *line, t_lexer *lexer)
{
	lexer->line = line;
	printf("LEXER LINE = %s\n", lexer->line);
	lexer->index = 0;
	lexer->i_val = lexer->line[lexer->index];
	lexer->state = GENERAL;
	lexer->tokens = NULL;
}

void	update_lex_state(t_lexer *lexer)
{
	if (lexer->state == GENERAL)
	{
		if (lexer->i_val == '\'')
			lexer->state = SINGLE_QUOTE;
		else if (lexer->i_val == '"')
			lexer->state = DOUBLE_QUOTE;
	}
	else if (lexer->state == SINGLE_QUOTE && lexer->i_val == '\'')
		lexer->state = GENERAL;
	else if (lexer->state == DOUBLE_QUOTE && lexer->i_val == '"')
		lexer->state = GENERAL;
}

int	lexer_exec(t_lexer *lexer)
{
	while (lexer->line[lexer->index])
	{
		lexer->i_val = lexer->line[lexer->index];
		while (lexer->line[lexer->index] && is_space(lexer))
		{
			lexer->index++;
			lexer->i_val = lexer->line[lexer->index];
		}
		if (!lexer->line[lexer->index])
			break ;
		if (is_operator(lexer))
			handle_operator(lexer);
		else
			handle_word(lexer);
	}
	add_token(&(lexer->tokens), new_token("", END));
	return (1);
}


