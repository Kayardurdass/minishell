SRCS = ./src/minishell.c ./src/parsing.c ./src/utils.c ./src/exec.c #./src/parsing_handling.c
OBJDIR = obj
OBJS = ${SRCS:./src/%.c=./$(OBJDIR)/%.o}
DEPS = $(OBJS:.o=.d)
NAME = minishell
CC = cc
CFLAGS = -g3 -MMD -MP
LIBFT = ./libft/libft.a
INCLUDE = -I./include -I./libft/include
LINKER = -lreadline -L./libft/ -lft

YELLOW = \033[33m
GREEN = \033[32m
CYAN = \033[36m
RESET = \033[0m

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	@echo "$(YELLOW)Building $(NAME)...$(RESET)"
	@$(CC) $(CFLAGS) $(OBJS) $(LINKER) -o $(NAME)
	@echo "$(GREEN)Build successful!$(RESET)"

$(LIBFT):
	@make -sC ./libft/

$(OBJDIR):
	@mkdir -p $(OBJDIR)

$(OBJDIR)/%.o: ./src/%.c | $(OBJDIR)
	@$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

clean:
	@echo "$(GREEN)Cleaning up...$(RESET)"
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
