/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asautier <asautier@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/22 16:52:06 by asautier          #+#    #+#             */
/*   Updated: 2026/06/25 19:04:15 by asautier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	g_sigcode;

int	main(int ac, char **av, char **envp)
{
	char *line;
	(void)av;
	(void)envp;
	t_lexer lexer;

	if (ac < 1)
		return (0);
	handle_signals();
	while (1)
	{
		rl_on_new_line();
		line = readline("minishell$ ");
		if (!line)
			break;
		add_history(line);
		init_lex(line, &lexer);
		lexer_exec(&lexer);
		t_token	*temp = lexer.tokens;
		//printf("type: %d value: %s\n", lexer.tokens->type, lexer.tokens->value);
		while (temp)
		{
			printf("type: %d value: %s\n", temp->type, temp->value);
			temp = temp->next;
		}
		checker(lexer.tokens);
		t_cmd *cmds = parse(lexer.tokens);
		if (!cmds && g_sigcode == SIGINT)
		{
			g_sigcode = 0;
			destroy_tokens(&lexer.tokens);
			continue ;
		}
		//expander
		//exec
	}
	rl_clear_history();
	return (0);
}
