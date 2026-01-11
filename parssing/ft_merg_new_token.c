
#include "../includes/minishell.h"

char	*ft_join_and_replace_string(char *old_str, char *add_string)
{
	char	*new_string;

	new_string = ft_strjoin(old_str, add_string);
	if (!new_string)
	{
		ft_malloc_adress(0, FREE_ONE, old_str);
		return (NULL);
	}
	ft_malloc_adress(0, FREE_ONE, old_str);
	return (new_string);
}

static char	*ft_collect_token(t_token *begin_token)
{
	char	*str;
	t_token	*tmp;
	t_token	*prev_token;

	tmp = begin_token;
	prev_token = tmp;
	str = ft_strdup(begin_token->value);
	while (tmp->next && tmp->next->join == 1)
	{
		tmp = tmp->next;
		if (tmp->start_space == 1)
			return (str);
		if (prev_token->end_space == 1 || tmp->is_split == 1)
		{
			str = ft_join_and_replace_string(str, " ");
			if (!str)
				return (NULL);
		}
		str = ft_join_and_replace_string(str, tmp->value);
		if (!str)
			return (NULL);
		prev_token = tmp;
	}
	return (str);
}

static void	ft_handle_normal_token(t_token **tmp, t_n_token **toke, int ambig)
{
	char	*merge_str;

	merge_str = ft_collect_token(*tmp);
	if (!merge_str)
		return ;
	ft_add_new_token_back(toke, create_new_token(merge_str, (*tmp)->type,
			ambig));
	ft_malloc_adress(0, FREE_ONE, merge_str);
	while ((*tmp)->next && (*tmp)->next->join == 1)
	{
		if ((*tmp)->next->start_space == 1)
		{
			break ;
		}
		(*tmp) = (*tmp)->next;
	}
}

static t_n_token	*create_new_token_list(t_token *token)
{
	t_n_token	*new_token;
	t_token		*tmp;
	int			is_ambiguous;

	new_token = NULL;
	tmp = token;
	while (tmp)
	{
		is_ambiguous = tmp->ambiguous;
		if (tmp->type == EXPAND && tmp->is_split == 1 && (tmp->join == 0
				|| tmp->join == 1))
		{
			ft_split_and_join_expanded_var(&tmp, &new_token, is_ambiguous);
		}
		else
			ft_handle_normal_token(&tmp, &new_token, is_ambiguous);
		tmp = tmp->next;
	}
	return (new_token);
}

void	merge_the_joined_token(t_token **token, t_data *data)
{
	t_n_token	*new_token;

	if (!token || !*token | !data)
		return ;
	new_token = create_new_token_list(*token);
	if (!new_token)
		return ;
	free_header_list(token);
	ft_calcule_num_of_cmd(&new_token, data);
	if (ft_organize_all_commands(&new_token, data) == -1)
		return ;
	data->to_tokens = new_token;
	ft_cmd_execution(data);
	ft_unlink_heredoc(data->cmds);
}
