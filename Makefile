#====Config====#

BOLD   := \033[1m
RESET  := \033[0m
GREEN  := \033[32m
CYAN   := \033[36m
YELLOW := \033[33m
RED    := \033[31m
MAGENTA := \033[35m
BLUE   := \033[34m

define PRINT_HEADER
	@echo "$(CYAN)$(BOLD)"
	@echo "                                                "
	@echo "  ███████╗████████╗██████╗ ██████╗ ██╗███╗   ██╗████████╗███████╗"
	@echo "  ██╔════╝╚══██╔══╝██╔══██╗██╔══██╗██║████╗  ██║╚══██╔══╝██╔════╝"
	@echo "  █████╗     ██║   ██████╔╝██████╔╝██║██╔██╗ ██║   ██║   █████╗  "
	@echo "  ██╔══╝     ██║   ██╔═══╝ ██╔══██╗██║██║╚██╗██║   ██║   ██╔══╝  "
	@echo "  ██║        ██║   ██║     ██║  ██║██║██║ ╚████║   ██║   ██║     "
	@echo "  ╚═╝        ╚═╝   ╚═╝     ╚═╝  ╚═╝╚═╝╚═╝  ╚═══╝   ╚═╝   ╚═╝     "
	@echo "$(RESET)"
	@echo "$(MAGENTA)$(BOLD) ╔══════════════════════════════════════════════════════════════════╗$(RESET)"
	@echo "$(MAGENTA)$(BOLD) ║$(RESET)  $(BOLD)Lib:$(RESET) $(GREEN)$(NAME)$(RESET)  │  $(BOLD)CC:$(RESET) $(YELLOW)$(CC)$(RESET)  │  $(BOLD)Flags:$(RESET) $(BLUE)$(CFLAGS)$(RESET)  $(MAGENTA)$(BOLD)║$(RESET)"
	@echo "$(MAGENTA)$(BOLD) ╚══════════════════════════════════════════════════════════════════╝$(RESET)\n"
endef

NAME = libftprintf.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
SRC = ft_printf.c ft_print_text.c ft_print_num.c
OBJ = $(SRC:.c=.o)

#====Rules====#
all: $(NAME)

$(NAME): $(OBJ) libft/libft.a
	$(PRINT_HEADER)
	@echo "\n$(BOLD)$(CYAN)📦 making .o files$(RESET)"
	@echo "\n$(BOLD)$(CYAN)📦 Archiving library $(NAME)...$(RESET)\n"
	ar rcs $(NAME) $(OBJ) libft_objs/*.o
	@echo "\n$(BOLD)$(GREEN)✨ $(NAME) compiled successfully!$(RESET)\n"

%.o: %.c ft_printf.h
	@$(CC) $(CFLAGS) -c $< -o $@

libft/libft.a: lib-check
	@$(MAKE) -C libft > /dev/null
	@mkdir -p libft_objs
	@cd libft_objs && ar x ../libft/libft.a

lib-check:

clean:
	@echo "\n$(BOLD)$(YELLOW)🧹 Removing object files (.o)...$(RESET)\n"
	$(MAKE) -C libft clean > /dev/null
	rm -fr $(OBJ)
	rm -fr libft_objs
	@echo "\n$(GREEN)✔ Object files removed.$(RESET)\n"

fclean: clean
	@echo "\n$(BOLD)$(RED)🗑️  Removing $(NAME)...$(RESET)\n"
	$(MAKE) -C libft fclean > /dev/null
	rm -fr $(NAME)
	@echo "\n$(GREEN)✔ Full cleanup completed.$(RESET)\n"

re: fclean all

.PHONY: all clean fclean re lib-check