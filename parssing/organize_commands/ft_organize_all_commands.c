
#include "../../includes/minishell.h"

static void	add_cmd_to_list(t_cmd_args **head, t_cmd_args *new_cmd)
{
	t_cmd_args	*current;

	if (!*head)
	{
		*head = new_cmd;
		return ;
	}
	current = *head;
	while (current->next)
		current = current->next;
	current->next = new_cmd;
}

static int	ft_count_command_args(t_n_token *start)
{
	t_n_token	*temp;
	int			arg_count;

	arg_count = 0;
	temp = start;
	while (temp && temp->n_type != PIPE)
	{
		if (ft_is_token_word(temp->n_type))
			arg_count++;
		else if (ft_is_redirection_tokens(temp->n_type))
			temp = temp->next;
		if (temp)
			temp = temp->next;
	}
	return (arg_count);
}

static int	ft_process_command_args(t_n_token **current, t_cmd_args *new_cmd)
{
	int	arg_index;

	arg_index = 0;
	while (*current && (*current)->n_type != PIPE)
	{
		if ((*current)->content[0] == '\0' && (*current)->n_type == EXPAND)
		{
			*current = (*current)->next;
			continue ;
		}
		if (ft_handle_my_new_token(current, new_cmd, &arg_index) == -1)
			return (-1);
	}
	if (new_cmd->args)
		new_cmd->args[arg_index] = NULL;
	return (0);
}

static t_cmd_args	*create_new_cmd(void)
{
	t_cmd_args	*new_cmd;

	new_cmd = ft_malloc_adress(sizeof(t_cmd_args), ALLOCATE, 0);
	new_cmd->args = NULL;
	new_cmd->argc = 0;
	new_cmd->redirections = NULL;
	new_cmd->next = NULL;
	return (new_cmd);
}

int	ft_organize_all_commands(t_n_token **lst, t_data *data)
{
	t_n_token	*current;
	t_cmd_args	*new_cmd;
	int			arg_count;

	if (!lst || !*lst || !data)
		return (-1);
	current = *lst;
	data->cmds = NULL;
	while (current)
	{
		new_cmd = create_new_cmd();
		if (!new_cmd)
			return (write(2, "new cmd\n", 8), -1);
		arg_count = ft_count_command_args(current);
		if (ft_allocate_cmds_args(new_cmd, arg_count) != 0)
			return (free_struct_of_cmds(new_cmd), free_header_list_1(lst),
				new_cmd = NULL, lst = NULL, -1);
		if (ft_process_command_args(&current, new_cmd) != 0)
			return (free_struct_of_cmds(new_cmd), free_header_list_1(lst),
				new_cmd = NULL, lst = NULL, -1);
		add_cmd_to_list(&data->cmds, new_cmd);
		if (current && current->n_type == PIPE)
			current = current->next;
	}
	return (0);
}
