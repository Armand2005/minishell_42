/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*                                                +#+#+#+#+#+   +#+           */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*
** Handler SIGINT specifique a la saisie du heredoc.
** rl_event_hook force readline a utiliser un mode d'attente par
** "polling" (select() avec timeout) plutot qu'un simple read()
** bloquant : elle rappelle regulierement cette fonction crochet
** et verifie rl_done a chaque tour, ce qui laisse une chance a
** notre Ctrl-C d'etre pris en compte sans attendre une touche de plus.
*/
static int	sig_event(void)
{
	return (0);
}

static void	heredoc_sigint_handler(int code)
{
	g_sigcode = code;
	rl_done = 1;
}

static void	set_heredoc_sigint(void)
{
	struct sigaction	sig;

	sigemptyset(&sig.sa_mask);
	rl_event_hook = &sig_event;
	sig.sa_handler = &heredoc_sigint_handler;
	sig.sa_flags = SA_RESTART;
	sigaction(SIGINT, &sig, NULL);
}

/*
** Le token du delimiteur peut contenir des quotes litterales,
** ex: "EOF" ou 'EOF' (le lexer ne les retire pas).
** On les retire ici pour obtenir le vrai delimiteur a comparer,
** et on retient si des quotes etaient presentes: dans ce cas,
** bash desactive l'expansion des $VAR a l'interieur du heredoc.
** (l'expansion elle-meme sera branchee ici quand l'expander existera)
*/
static char	*clean_delim(char *raw, int *expand)
{
	char	*clean;
	size_t	i;
	size_t	j;

	*expand = 1;
	clean = malloc(ft_strlen(raw) + 1);
	if (!clean)
		exit_error("minishell: malloc failed");
	i = 0;
	j = 0;
	while (raw[i])
	{
		if (raw[i] == '\'' || raw[i] == '"')
			*expand = 0;
		else
			clean[j++] = raw[i];
		i++;
	}
	clean[j] = '\0';
	return (clean);
}

static char	*generate_heredoc_tmpname(void)
{
	static int	count = 0;
	char		*pid_str;
	char		*num;
	char		*base;
	char		*name;

	pid_str = ft_itoa(getpid());
	num = ft_itoa(count++);
	base = ft_strjoin("/tmp/.mshell_hd_", pid_str);
	name = ft_strjoin(base, num);
	free(pid_str);
	free(base);
	free(num);
	return (name);
}

/*
** Boucle de saisie du heredoc avec readline(). Le SIGINT est gere
** via rl_event_hook (voir set_heredoc_sigint) pour pouvoir sortir
** immediatement sans attendre un caractere supplementaire.
*/
static char	*collect_heredoc(char *delim, int expand)
{
	char	*line;
	char	*tmpname;
	int		fd;

	(void)expand;
	tmpname = generate_heredoc_tmpname();
	fd = open(tmpname, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd < 0)
		exit_error("minishell: heredoc: cannot create temp file");
	g_sigcode = 0;
	set_heredoc_sigint();
	while (1)
	{
		line = readline("> ");
		if (g_sigcode == SIGINT)
		{
			if (line)
				free(line);
			close(fd);
			unlink(tmpname);
			free(tmpname);
			rl_event_hook = NULL;
			handle_signals();
			return (NULL);
		}
		if (!line)
		{
			ft_printf("minishell: warning: here-document delimited ");
			ft_printf("by end-of-file (wanted `%s')\n", delim);
			break ;
		}
		if (strcmp(line, delim) == 0)
		{
			free(line);
			break ;
		}
		ft_putstr_fd(line, fd);
		ft_putstr_fd("\n", fd);
		free(line);
	}
	close(fd);
	rl_event_hook = NULL;
	handle_signals();
	return (tmpname);
}

char	*read_heredoc(char *raw_delim)
{
	char	*delim;
	char	*tmpname;
	int		expand;

	delim = clean_delim(raw_delim, &expand);
	tmpname = collect_heredoc(delim, expand);
	free(delim);
	return (tmpname);
}
