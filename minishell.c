
#include "./includes/minishell.h"

void	free_header_list(t_token **header)
{
	t_token	*cur;
	t_token	*next;

	if (!header || !*header)
		return ;
	cur = *header;
	while (cur)
	{
		next = cur->next;
		if (cur->value)
			ft_malloc_adress(0, FREE_ONE, cur->value);
		ft_malloc_adress(0, FREE_ONE, cur);
		cur = next;
	}
	*header = NULL;
}

static void	check_delmiter(t_token **token)
{
	t_token	*tmp;
	t_token	*cur;

	tmp = *token;
	while (tmp)
	{
		if (tmp->type == 4 && tmp->next)
		{
			cur = tmp->next;
			cur->delimiter = DELIMITER;
			while (cur->next && cur->next->join == 1)
			{
				cur = cur->next;
				cur->delimiter = DELIMITER;
			}
			tmp = cur;
		}
		tmp = tmp->next;
	}
}

static int	ft_check_promt_readline(char *prompt)
{
	int	i;
	int	has_non_whitespace;

	if (prompt == NULL)
	{
		ft_malloc_adress(0, FREE_ALL, NULL);
		write(2, "exit\n", 5);
		return (-1);
	}
	i = 0;
	has_non_whitespace = 0;
	while (prompt[i])
	{
		if (prompt[i] != ' ' && prompt[i] != '\t' && prompt[i] != '\n'
			&& prompt[i] != '\r')
		{
			has_non_whitespace = 1;
			break ;
		}
		i++;
	}
	if (has_non_whitespace)
		add_history(prompt);
	return (get_status());
}

int	main(int ac, char *av[], char *envp[])
{
	t_data	data;
	char	*prompt;

	ft_init_data_and_env(&data, ac, av, envp);
	while (1)
	{
		handel_signals();
		signal_state(0);
		data.token = NULL;
		prompt = readline("\001\033[1;93m\002minishell->$\001\033[0m\002 ");
		if (ft_check_promt_readline(prompt) == -1)
			return (get_status());
		if (ft_tokenizing_the_input(prompt, &data.token)
			|| (check_syntax_error(data.token, &data) && data.token))
		{
			free(prompt);
			set_status(2);
			continue ;
		}
		check_delmiter(&data.token);
		ft_expand(data.token, &data.to_env, &data.to_process);
		merge_the_joined_token(&data.token, &data);
		free(prompt);
	}
	return (0);
}
