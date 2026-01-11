NAME = minishell

CC = cc

FLAGS = -Wall -Wextra -Werror

BUILT_IN_DIR =		./built-in
BUILT_IN_UTILS =	./built_in_utils
HELPER_FUNC_DIR =	./helper_func
EXECUTION_HELPER =	./execution_helper
EXECUTION =			./execution
PARSSING =			./parssing
MAIN_SRC =			minishell.c

BUILT_IN_DIR_SRCS = 		$(BUILT_IN_DIR)/ft_cd.c \
							$(BUILT_IN_DIR)/ft_echo.c \
							$(BUILT_IN_DIR)/ft_env.c \
							$(BUILT_IN_DIR)/ft_pwd.c \
							$(BUILT_IN_DIR)/ft_export.c \
							$(BUILT_IN_DIR)/ft_unset.c \
							$(BUILT_IN_DIR)/ft_exit.c

BUILT_IN_UTILS_SRC =		$(BUILT_IN_UTILS)/ft_export_utils1.c \
							$(BUILT_IN_UTILS)/ft_export_utils2.c \
							$(BUILT_IN_UTILS)/ft_export_utils3.c \
							$(BUILT_IN_UTILS)/ft_export_utils4.c \
							$(BUILT_IN_UTILS)/ft_export_utils5.c \
							$(BUILT_IN_UTILS)/ft_export_utils6.c \
							$(BUILT_IN_UTILS)/ft_process_export_args.c \
							$(BUILT_IN_UTILS)/ft_exit_utils.c \
							$(BUILT_IN_UTILS)/ft_cd_utils1.c \
							$(BUILT_IN_UTILS)/ft_cd_utils2.c

HELPER_FUNC_DIR_SRCS =		$(HELPER_FUNC_DIR)/ft_strcmp.c \
							$(HELPER_FUNC_DIR)/ft_split.c \
							$(HELPER_FUNC_DIR)/ft_strjoin.c \
							$(HELPER_FUNC_DIR)/ft_calloc.c \
							$(HELPER_FUNC_DIR)/ft_memset.c \
							$(HELPER_FUNC_DIR)/ft_strlen.c \
							$(HELPER_FUNC_DIR)/ft_strdup.c \
							$(HELPER_FUNC_DIR)/ft_memcpy.c \
							$(HELPER_FUNC_DIR)/init_env_list.c \
							$(HELPER_FUNC_DIR)/ft_strndup.c \
							$(HELPER_FUNC_DIR)/ft_malloc.c \
							$(HELPER_FUNC_DIR)/ft_strchr.c \
							$(HELPER_FUNC_DIR)/ft_substr.c \
							$(HELPER_FUNC_DIR)/ft_split_cmd.c \
							$(HELPER_FUNC_DIR)/ft_init_env_utils.c \
							$(HELPER_FUNC_DIR)/ft_strncpy.c \
							$(HELPER_FUNC_DIR)/ft_itoa.c

EXECUTION_HELPER_DIR_SRCS = $(EXECUTION_HELPER)/ft_get_env_in_arr.c \
							$(EXECUTION_HELPER)/ft_lst_size_env.c \
							$(EXECUTION_HELPER)/ft_heredoc_utils1.c \
							$(EXECUTION_HELPER)/ft_open_pipes.c \
							$(EXECUTION_HELPER)/ft_handle_heredoc.c \
							$(EXECUTION_HELPER)/ft_expand_dollar_heredoc_utils1.c \
							$(EXECUTION_HELPER)/ft_expand_dollar_heredoc_utils2.c \
							$(EXECUTION_HELPER)/ft_check_have_quote.c \
							$(EXECUTION_HELPER)/ft_close_saved_std.c \
							$(EXECUTION_HELPER)/ft_unlink_heredoc.c \
							$(EXECUTION_HELPER)/ft_does_i_have_heredoc.c

EXECUTION_DIR_SRCS =		$(EXECUTION)/ft_create_here_doc.c \
							$(EXECUTION)/ft_get_new_delimiter.c \
							$(EXECUTION)/ft_prepare_to_exec.c \
							$(EXECUTION)/ft_set_up_redirection.c \
							$(EXECUTION)/ft_join_paths.c \
							$(EXECUTION)/ft_get_path_from_env.c \
							$(EXECUTION)/ft_run_one_cmd.c \
							$(EXECUTION)/ft_get_random_file_name.c \
							$(EXECUTION)/ft_check_is_built_in.c \
							$(EXECUTION)/ft_expand_dollar_heredoc.c \
							$(EXECUTION)/ft_intial_data.c \
							$(EXECUTION)/ft_execute_child_command.c \
							$(EXECUTION)/ft_excute_firts_cmd.c \
							$(EXECUTION)/ft_excute_middle_cmd.c \
							$(EXECUTION)/ft_excute_last_cmd.c \
							$(EXECUTION)/ft_execve_width_slash.c \
							$(EXECUTION)/ft_execve_simple.c \
							$(EXECUTION)/ft_handle_redirection_only.c \
							$(EXECUTION)/ft_execute_multi_pipe.c \
							$(EXECUTION)/ft_wait_children.c \
							$(EXECUTION)/ft_get_path_for_execution.c \
							$(EXECUTION)/ft_open_all_heredoc.c \
							$(EXECUTION)/ft_is_redirection_tokens.c \
							$(EXECUTION)/ft_is_token_word.c \
							$(EXECUTION)/ft_signal.c \
							$(EXECUTION)/ft_calcul_cammands.c

PARSSING_SRC =				$(PARSSING)/tokenizer/token_utils1.c \
							$(PARSSING)/tokenizer/token_utils2.c \
							$(PARSSING)/tokenizer/tokenizer.c \
							$(PARSSING)/find_closed_quote.c \
							$(PARSSING)/functions1.c \
							$(PARSSING)/other_function.c \
							$(PARSSING)/functions2.c \
							$(PARSSING)/syntax_error.c \
							$(PARSSING)/expand/expand_utils1.c \
							$(PARSSING)/expand/expand_utils2.c \
							$(PARSSING)/expand/expand_utils3.c \
							$(PARSSING)/expand/expand_utils4.c \
							$(PARSSING)/expand/expand_utils5.c \
							$(PARSSING)/expand/expand.c \
							$(PARSSING)/organize_commands/ft_organize_all_commands.c \
							$(PARSSING)/organize_commands/ft_organize_all_commands_utils.c \
							$(PARSSING)/ft_merg_new_token.c \
							$(PARSSING)/file_init.c \
							$(PARSSING)/organize_commands/ft_free_all.c

SRCS = $(BUILT_IN_DIR_SRCS) $(BUILT_IN_UTILS_SRC) $(HELPER_FUNC_DIR_SRCS) $(EXECUTION_HELPER_DIR_SRCS) $(EXECUTION_DIR_SRCS) $(PARSSING_SRC) $(MAIN_SRC) 

OBJS = $(SRCS:.c=.o)

all : $(NAME)

$(NAME) : $(OBJS)
	@ $(CC) $(OBJS) -lreadline -o $(NAME)

%.o : %.c
	@ $(CC) $(FLAGS) -c $< -o $@

.SECONDARY : $(OBJS)

clean:
	@ rm -f $(OBJS)

fclean: clean
	@ rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re