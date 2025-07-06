SRCS = ./src/minishell.c ./src/parsing.c ./src/utils.c ./src/exec.c ./src/built_in.c ./src/spaces.c ./src/pipes.c ./src/redirections.c ./src/quotes.c
OBJDIR = obj
OBJS = ${SRCS:./src/%.c=./$(OBJDIR)/%.o}
DEPS = $(OBJS:.o=.d)
	NAME = minishell
	CC = cc
	CFLAGS = -g3 -MMD -MP
	LIBFT = ./libft/libft.a
	INCLUDE = -I./include -I./libft/include
	LINKER = -lreadline -L./libft/ -lft

YELLOW = \x1b[33m
GREEN = \x1b[32m
CYAN = \x1b[36m
RESET = \x1b[0m

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	@printf "$(YELLOW)Building $(NAME)...$(RESET)\n"
	@$(CC) $(CFLAGS) $(OBJS) $(LINKER) -o $(NAME)
	@printf "$(GREEN)Finished!$(RESET)\n"

$(LIBFT):
	@make -sC ./libft/

$(OBJDIR):
	@mkdir -p $(OBJDIR)

$(OBJDIR)/%.o: ./src/%.c | $(OBJDIR)
	@$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

clean:
	@printf "$(GREEN)Cleaning up...$(RESET)\n"
	@rm -f $(OBJS)
	@rm -f $(DEPS)
	@make clean -sC ./libft/

fclean: clean
	@rm -f $(NAME)
	@make fclean -sC ./libft/

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re
.SILENT: all clean fclean re
