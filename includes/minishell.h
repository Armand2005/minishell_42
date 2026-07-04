/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asautier <asautier@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/22 15:12:01 by asautier          #+#    #+#             */
/*   Updated: 2026/06/01 14:23:19 by asautier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <unistd.h>
# include <sys/stat.h>
# include <string.h>
# include <dirent.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <sys/resource.h>
# include <signal.h>
# include "../libft/libft.h"

typedef enum e_lex_state
{
	GENERAL,
	SINGLE_QUOTE,
	DOUBLE_QUOTE
}	t_lex_state;

typedef enum e_token_type
{
	WORD,
	PIPE,
	REDIR_IN,
	REDIR_OUT,
	APPEND,
	HEREDOC,
	END
}	t_token_type;

typedef	struct s_lexer
{
	char	*line;
	int	index;
	char	i_val;
	struct s_token	*tokens;
	t_lex_state state;
}	t_lexer;

typedef struct s_token
{
	t_token_type type;
	char *value;
	struct s_token	*next;
}	t_token;

typedef struct s_cmd
{
	char	**argv;
	char	*infile;
	char	*outfile;
	int	append;
	struct s_cmd	*next;
}	t_cmd;

extern int g_sigcode;

//utils.c
void    exit_error(char *error_msg);
void	handle_signals();

//LEXER
//token_utils.c
t_token	*new_token(char *value, t_token_type type);
void	add_token(t_token **t_list, t_token *new);
void	destroy_tokens(t_token **t_list);
void	create_token(t_lexer lexer);

//LEXER
//lexer_init.c
void	init_lex(char *line, t_lexer *lexer);
void    update_lex_state(t_lexer *lexer);
int     lexer_exec(t_lexer *lexer);
//lexer_utils.c
int	is_space(t_lexer *lexer);
int	is_operator(t_lexer *lexer);
void	handle_operator(t_lexer *lexer);
void	handle_word(t_lexer *lexer);

//PARSER
//checker.c
int	checker(t_token *token_list);
//parser.c
t_cmd	*parse(t_token *token_list);
//parser_utils.c
int	is_token_redir(t_token *token);
t_cmd	*new_cmd(void);
void	add_cmd(t_cmd **cmd_list, t_cmd *new);
void	free_cmd_content(t_cmd *cmd);
void	destroy_cmd_list(t_cmd **cmd_list);
//heredoc.c
char	*read_heredoc(char *raw_delim);

#endif
