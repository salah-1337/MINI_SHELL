
#include "../includes/minishell.h"

int	is_digit(char x)
{
	if (x >= '0' && x <= '9')
		return (1);
	return (0);
}

t_token	*create_token(char *content, t_lexer new_type, int x)
{
	t_token	*new_token;

	new_token = ft_malloc_adress((sizeof(t_token)), ALLOCATE, 0);
	new_token->value = ft_strdup(content);
	new_token->join = x;
	new_token->is_split = 0;
	new_token->type = new_type;
	new_token->end_space = 0;
	new_token->next = NULL;
	return (new_token);
}

t_n_token	*create_new_token(char *content, t_lexer new_type, int ambig)
{
	t_n_token	*new_token;

	new_token = ft_malloc_adress((sizeof(t_n_token)), ALLOCATE, 0);
	new_token->content = ft_strdup(content);
	new_token->n_type = new_type;
	new_token->ambiguous = ambig;
	new_token->next = NULL;
	return (new_token);
}

void	ft_add_token_back(t_token **lst, t_token *new)
{
	t_token	*new_node;
	t_token	*tmp;

	if (!new)
		return ;
	new_node = new;
	if (!(*lst))
		*lst = new_node;
	else
	{
		tmp = *lst;
		while (tmp->next)
		{
			tmp = tmp->next;
		}
		tmp->next = new_node;
	}
	new_node->next = NULL;
}

void	ft_add_new_token_back(t_n_token **lst, t_n_token *new)
{
	t_n_token	*new_node;
	t_n_token	*tmp;

	if (!new)
		return ;
	new_node = new;
	if (!(*lst))
		*lst = new_node;
	else
	{
		tmp = *lst;
		while (tmp->next)
		{
			tmp = tmp->next;
		}
		tmp->next = new_node;
	}
	new_node->next = NULL;
}
