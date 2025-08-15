##begin: SRCS
SRCS = ./src/analize.c ./src/built_in.c ./src/cd.c \
	./src/concat.c ./src/echo.c ./src/env.c ./src/exec.c \
	./src/expand.c ./src/export.c ./src/minishell.c \
	./src/parsing.c ./src/pwd.c ./src/tokenizer.c \
	./src/tokenizer2.c ./src/tokenizer3.c ./src/unset.c \
	./src/utils.c
##end: SRCS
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

update-src:
	@export LC_ALL=C; \
	lines="##begin: SRCS\n"; \
		  current="SRCS ="; \
		  tmp=$$(mktemp); \
		  find src/ -type f -name '*.c' -printf '%P\n' | sort > $$tmp; \
		  while IFS= read -r f; do \
		  git check-ignore -q "$${f}" && continue; \
		  if [ $$(echo "$${current} \.\/src\/$${f} \\\\\n" | wc -c) -ge 80 ]; then \
		  lines="$${lines}$${current} \\\\\n"; \
		  current="\t\.\/src\/$${f}"; \
		  else \
		  current="$${current} \.\/src\/$${f}"; \
		  fi; \
		  done < $$tmp; \
		  rm -f $$tmp; \
		  lines="$${lines}$${current}\n##end: SRCS"; \
		  sed -i "/^##begin: SRCS$$/,/^##end: SRCS$$/c\\$$lines" Makefile

-include $(DEPS)

.PHONY: all clean fclean re
.SILENT: all clean fclean re
