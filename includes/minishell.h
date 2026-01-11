
#ifndef MINISHELL_H
# define MINISHELL_H

# include <fcntl.h>
# include <limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

/*---------------------Built-in Flags-----------------------*/

# define NO_BUILTIN -1
# define ECHO_BUILTIN 1
# define PWD_BUILTIN 2
# define CD_BUILTIN 3
# define EXPORT_BUILTIN 4
# define UNSET_BUILTIN 5
# define ENV_BUILTIN 6
# define EXIT_BUILTIN 7

/*---------------------Allocation Flags--------------------*/

# define ALLOCATE 1
# define FREE_ALL 2
# define FREE_ONE 3

/*---------------------Enums-------------------------------*/

typedef enum e_lexer
{
	WORD,
	PIPE,
	IN,
	OUT,
	HERDOC,
	APP,
	EXPAND,
	DOLLAR,
	DELIMITER,
	QUOTED,
}							t_lexer;

/*--------------------Multi Pipe struct--------------------*/

typedef struct s_pipe_params
{
	char					**splited_path;
	char					**env_arr;
	int						input_fd;
	int						cmd_index;
}							t_pipe_params;

/*--------------------tokenizing struct--------------------*/

typedef struct s_v
{
	int						i;
	char					**str;
}							t_v;

typedef struct s_varible
{
	size_t					n;
	int						f_j;
	size_t					len;
	size_t					j;
}							t_varible;

typedef struct s_n_token
{
	char					*content;
	t_lexer					n_type;
	int						ambiguous;
	struct s_n_token		*next;
}							t_n_token;

typedef struct s_token
{
	t_lexer					type;
	char					*value;
	int						join;
	int						is_split;
	int						end_space;
	int						start_space;
	int						delimiter;
	int						ambiguous;
	struct s_token			*next;
}							t_token;

/*-------------------------Env Struct----------------------*/

typedef struct s_env_var
{
	char					*key;
	char					*value;
	struct s_env_var		*next;
}							t_env_var;

typedef struct s_env
{
	char					**env;
	t_env_var				*head;
}							t_env;

/*-------------------------Ft_malloc struct----------------*/

typedef struct s_malloc
{
	void					*saved_adress;
	struct s_malloc			*next;
}							t_malloc;

/*--------------Command organized for Execution Only-------*/

typedef struct s_redirection
{
	int						type;
	char					*filename;
	char					*tmp_file_name;
	int						ambiguous;
	struct s_redirection	*next;
}							t_redirection;

typedef struct s_cmd_args
{
	char					**args;
	int						argc;
	t_redirection			*redirections;
	struct s_cmd_args		*next;
}							t_cmd_args;

/*--------------------------Pipe struct---------------------*/

typedef struct s_pipe
{
	int						pipe_fd[2];
}							t_pipe;

/*--------------------------Process struct------------------*/

typedef struct s_procees_id
{
	int						save_in;
	int						save_out;
	int						flag_check_permission;
	int						flag_check_is_directory;
	int						total_cmd;
	int						cmd_current;
	pid_t					pid_last_child;
}							t_procees_id;

/*--------------------------Data struct --------------------*/

typedef struct s_data
{
	t_token					*token;
	t_n_token				*to_tokens;
	t_pipe					to_pipe;
	t_procees_id			to_process;
	t_env					to_env;
	t_cmd_args				*cmds;
}							t_data;

/*--------------------------Built in------------------------*/

int							ft_exit(t_data *data, char **args);
int							ft_cd(char **args, t_env *env, int argc);
int							ft_pwd(void);
int							ft_env(t_env *env);
int							ft_echo(char **args);
int							ft_export(t_data *data, char **str);
int							ft_unset_loop(t_data *data, char **args);
char						**split_cmd(char *str, char *sep);
int							ft_strcmp(const char *s1, const char *s2);
char						*ft_strjoin(char const *s1, char const *s2);
void						*ft_calloc(size_t nmemb, size_t size);
void						*ft_memset(void *s, int c, size_t n);
size_t						ft_strlen(const char *str);
char						*ft_strchr(const char *s, int c);
char						*ft_strdup(const char *src);
char						*ft_strndup(const char *str, size_t n);
void						*ft_memcpy(void *dest, const void *src, size_t n);
int							init_env_list(t_env *env, char **envp);
int							ft_isdigit(int c);

/*--------------------------Built in Utils---------------------*/

int							process_single_export_arg(t_data *data, char *arg);
int							update_pwd_vars(t_env *env, char *cwd,
								char *new_cwd, int is_from_getcwd);
void						ft_print_cwd(char *new_cwd);
char						*get_cd_target(char **args, t_env *env);
int							handle_cd_target(char **args, t_env *env,
								char *cwd);
void						print_cd_error(char *target);
int							create_new_env_var(t_env *env, const char *key,
								const char *value);
int							update_existing_env_var(t_env_var *tmp,
								const char *value);
char						*ft_getenv(t_env *env, const char *key);
void						ft_clean_cwd_and_new_cwd(char *cwd, char *new_cwd,
								int is_from_getcwd);
int							ft_atoi(const char *nptr, int *flag);
bool						ft_is_num_only(char *ptr);
int							ft_isdigit(int c);
int							ft_isalnum(int c);
t_env_var					*create_env_node(const char *key,
								const char *value);
void						append_env_node(t_env *env, t_env_var *new);
int							add_env_node_2(t_env *env, const char *key,
								const char *value);
int							add_env_node_for_only_variable(t_env *env,
								const char *key);
int							has_no_equals(const char *str);
int							ft_is_valid_value(const char *value);
int							ft_check_variable_is_valid(char *var_name);
void						ft_split_env_entry(const char *entry, char **key,
								char **value);
int							ft_process_export_args(t_data *data, char **args);
void						ft_print_error_export(char *args);
void						export_display_all(t_env *env);

/*--------------------------Signals---------------------------*/

void						handel_signals(void);
void						handler(int sig);
int							signal_state(int state);
int							get_status(void);
void						set_status(int val);
int							*init_status(void);
void						ft_init_data_and_env(t_data *data, int ac,
								char **av, char **envp);

/*--------------------------Execution Utils---------------------*/

int							ft_does_i_have_heredoc(t_cmd_args *cmds);
void						ft_unlink_heredoc(t_cmd_args *cmds);
void						ft_close_saved_std(t_data *data);
void						ft_check_redir_and_args(t_cmd_args *cur,
								t_data *data);
char						*ft_replace_variable_in_string(char *str,
								int var_start, int var_end, char *value);
int							ft_skip_dollar(char *str, int i);
int							find_var_end(char *str, int start);
void						copy_before_var(char *result, char *str,
								int before_len);
void						process_quoted_delimiter(int fd, char *buff);
void						process_unquoted_delimiter(t_data *data, int fd,
								char *buff);
char						**ft_get_env_in_arr(t_env_var *lst);
int							ft_open_pipes(t_data *data);
bool						ft_check_have_quote(char *str);
void						ft_add_env_with_validation(t_env *env, char *key,
								char *value, int *success_variable_added);

/*--------------------------Execution---------------------------*/

void						print_error_and_exit(char *cmd, char *msg,
								int exit_code);
void						check_and_execute_file(char *path_cmd,
								t_cmd_args *cur, char **env_arr, t_data *data);
void						ft_execute_multi_pipe(t_data *data,
								t_cmd_args *commands, char **splited_path,
								char **env_arr);
bool						ft_is_token_word(int token_type);
bool						ft_is_redirection_tokens(int token_type);
int							ft_open_all_heredoc(t_data *data);
int							ft_handle_heredoc(t_data *data,
								t_cmd_args *current);
char						**ft_get_path_for_execution(t_data *data);
int							ft_wait_children(t_data *data);
void						ft_execute_child_command(t_data *data,
								t_cmd_args *cur, char **splited_path,
								char **env_arr);
int							ft_execute_last_command(t_data *data,
								t_cmd_args *cur, t_pipe_params *params);
int							ft_execute_middle_command(t_data *data,
								t_cmd_args *cur, t_pipe_params *params);
int							ft_execute_first_command(t_data *data,
								t_cmd_args *cur, char **splited_path,
								char **env_arr);
void						ft_intial_data(t_data *data);
void						*ft_malloc_adress(size_t size, int flag, void *str);
int							ft_check_is_built_in(char **args);
int							ft_get_built_in_cmd(char **args, t_data *data);
char						*ft_expand_dollar_heredoc(t_data *data, char *str);
char						*get_var_env_name(char *str, int start, int end,
								int lenght);
char						*ft_get_value_of_var_from_env(t_data *data,
								char *var_name);
char						*ft_join_paths(char *path, char *cmd);
void						ft_execve_simple(t_data *data, t_cmd_args *cur,
								char **splited_path, char **env_arr);
int							ft_handle_redirection_only(t_data *data,
								t_cmd_args *cur);
int							ft_setup_redirections(t_cmd_args *cmd);
char						*ft_itoa(int n);
void						ft_execve_width_slash(t_data *data, t_cmd_args *cur,
								char **env_arr);
int							ft_run_one_cmd(t_data *data, t_cmd_args *cur,
								char **splited_path, char **env_arr);
int							ft_lst_size_env(t_env_var *lst);
int							ft_cmd_execution(t_data *data);
char						*ft_get_path_from_env(t_data *data);
int							ft_create_here_doc(t_data *data,
								char *tmp_file_name, char *delimiter);
char						*ft_get_new_delimiter(char *delimiter);
char						*ft_get_random_file_name(void);
void						ft_calcule_num_of_cmd(t_n_token **lst,
								t_data *data);

/*--------------------------function tokenizing ----------------------------*/

void						free_struct_of_cmds(t_cmd_args *lst);
void						free_header_list_1(t_n_token **header);
char						*ft_join_and_replace_string(char *old_str,
								char *add_string);
int							ft_check_is_ambiguous(t_token *cur_toke,
								t_token *token);
void						ft_split_and_join_expanded_var(t_token **tmp,
								t_n_token **new_token, int is_ambiguous);
int							ft_organize_all_commands(t_n_token **lst,
								t_data *data);
int							ft_handle_my_new_token(t_n_token **current,
								t_cmd_args *new_cmd, int *arg_index);
int							ft_allocate_cmds_args(t_cmd_args *new_cmd,
								int arg_count);
void						merge_the_joined_token(t_token **token,
								t_data *data);
void						ft_handle_simple_token(t_token **tmp);
int							ft_count_args(char *str);
void						ft_handl_exit_status(t_token **tmp,
								t_procees_id *process);
void						free_header_list(t_token **header);
void						ft_handl_envirnement_var(t_token **tmp, t_env *env,
								t_token *token);
void						ft_handl_question_mark(t_n_token **tmps,
								t_procees_id *process);
char						*ft_strncpy(char *dest, const char *src, size_t n);
void						ft_new_parsing_expanded_var(char *str,
								t_n_token **head, char ch, size_t *c);
void						ft_split_non_expand_var(char *str, t_n_token **head,
								size_t *j, size_t *c);
void						ft_hanld_just_expanded_token(char *check,
								t_token **token, size_t *pos, int *f_j);
char						*ft_bring_var_name_without_dollar(char *string,
								size_t *n);
char						*ft_bring_var_nam_with_dollar(char *string,
								size_t *n);
char						*extract_variable_name_with_dollar(char *check,
								size_t *n, int with_dollar);
int							is_operatore(char c);
int							is_digit(char x);
int							is_alphabet(int c);
int							is_space(char ch);
int							is_redirction(char *str);
int							is_quote(char c);
int							ft_isalnum(int x);
int							ft_check_is_expand(char c);
int							ft_find_closed_quote(char *str, char q);
void						ft_add_token_back(t_token **lst, t_token *new);
int							check_closed_quote(char *str);
t_token						*create_token(char *content, t_lexer new_type,
								int x);
char						*ft_extract_the_input_with_quote(const char *str,
								size_t *i);
int							check_syntax_error(t_token *token, t_data *data);
void						ft_add_new_token_back(t_n_token **lst,
								t_n_token *new);
t_n_token					*create_new_token(char *content, t_lexer new_type,
								int ambig);
char						*ft_extract_the_input_with_quote_2(char *str,
								int i);
char						**ft_split(char const *s, char c);
int							ft_tokenizing_the_input(char *check,
								t_token **token);
void						ft_add_operatore(char *tok, size_t *index,
								t_token **token);
void						ft_expand(t_token *token, t_env *env,
								t_procees_id *process);
void						ft_handle_expand(char *check, t_token **token,
								size_t *n, int *f_j);
void						ft_handle_space(char *check, size_t *n, int *f_j);
int							ft_handle_quote(char *check, size_t *n,
								t_token **token, int *f_j);
int							ft_check_is_dollar_inside_quote(char *ptr);
int							check_quote(char *str, int x);
char						*ft_expand_var_outside(char *var, t_env *env,
								int flag_expand);
char						*ft_add_word_as_string(char *toke, size_t *x,
								size_t *n);
char						*ft_expand_and_join(t_n_token *str, t_env *env,
								t_procees_id *process);
char						*ft_split_string(char *str_s, t_env *env,
								t_procees_id *process);
int							count_nbr_of_string(char **s);
void						free_tab(char **s);
char						*remove_extra_spaces(char *str);
char						*ft_add_word_as_token(char *toke, size_t *x,
								size_t *n, int c);
char						*ft_substr(char const *s, unsigned int start,
								size_t len);
#endif