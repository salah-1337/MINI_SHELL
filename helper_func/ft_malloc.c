
#include "../includes/minishell.h"

static void	ft_free_one(t_malloc **lst, void *str)
{
	t_malloc	*cur;
	t_malloc	*prev;

	if (!lst || !*lst || !str)
		return ;
	prev = NULL;
	cur = *lst;
	while (cur)
	{
		if (str == cur->saved_adress)
		{
			if (prev == NULL)
				*lst = cur->next;
			else
				prev->next = cur->next;
			free(cur->saved_adress);
			free(cur);
			return ;
		}
		prev = cur;
		cur = cur->next;
	}
}

static t_malloc	*ft_new_node_malloc(void *data)
{
	t_malloc	*node;

	node = malloc(sizeof(t_malloc));
	if (!node)
	{
		write(2, "malloc() failed\n", 16);
		ft_malloc_adress(0, FREE_ALL, 0);
		exit(EXIT_FAILURE);
	}
	node->saved_adress = data;
	node->next = NULL;
	return (node);
}

static void	ft_add_node(t_malloc **lst, t_malloc *node_malloced)
{
	t_malloc	*cur;

	if (!lst || !node_malloced)
		return ;
	if (*lst == NULL)
		*lst = node_malloced;
	else
	{
		cur = *lst;
		while (cur->next)
			cur = cur->next;
		cur->next = node_malloced;
	}
}

static void	free_lst(t_malloc **lst)
{
	t_malloc	*cur;
	t_malloc	*tmp;

	if (!lst || !*lst)
		return ;
	cur = *lst;
	while (cur)
	{
		tmp = cur;
		cur = cur->next;
		if (tmp->saved_adress)
			free(tmp->saved_adress);
		free(tmp);
	}
	*lst = NULL;
}

void	*ft_malloc_adress(size_t size, int flag, void *str)
{
	static t_malloc	*head = NULL;
	void			*ptr;
	t_malloc		*new_node;

	if (flag == ALLOCATE)
	{
		if (size == 0)
			return (NULL);
		ptr = malloc(size);
		if (!ptr)
		{
			write(2, "malloc() failed\n", 16);
			ft_malloc_adress(0, FREE_ALL, 0);
			exit(EXIT_FAILURE);
		}
		new_node = ft_new_node_malloc(ptr);
		ft_add_node(&head, new_node);
		ft_memset(ptr, 0, size);
		return (ptr);
	}
	else if (flag == FREE_ALL)
		return (free_lst(&head), NULL);
	else if (flag == FREE_ONE)
		return (ft_free_one(&head, str), NULL);
	return (NULL);
}
