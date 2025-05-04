SRCS = ./src/minishell.c ./src/parsing.c ./src/utils.c
OBJDIR = obj
OBJS = ${SRCS:./src/%.c=./$(OBJDIR)/%.o}
DEPS = $(OBJS:.o=.d)
NAME = minishell
CC = cc
CFLAGS = -g3 -MMD -MP
LIBFT = ./libft/
INCLUDE = -I./include -I$(LIBFT)/include
LINKER = -lreadline -L$(LIBFT) -lft

YELLOW = \033[33m
GREEN = \033[32m
CYAN = \033[36m
RESET = \033[0m

all: $(NAME)

$(NAME): $(OBJS)
	@echo "$(YELLOW)Building $(NAME)...$(RESET)"
	@$(CC) $(CFLAGS) $(OBJS) $(LINKER) -o $(NAME)
	@echo "$(GREEN)Build successful!$(RESET)"

$(OBJDIR):
	@mkdir -p $(OBJDIR)

$(OBJDIR)/%.o: ./src/%.c | $(OBJDIR)
	@$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

clean:
	@echo "$(GREEN)Cleaning up...$(RESET)"
	@rm -f $(OBJS)

fclean: clean
	@rm -f $(NAME)

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re
.SILENT: all clean fclean re
