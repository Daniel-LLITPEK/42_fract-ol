# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dstreck <dstreck@student.42heilbronn.de>   +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/26 18:15:13 by dstreck           #+#    #+#              #
#    Updated: 2026/01/16 15:48:30 by dstreck          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME := fractol

SRC_DIR := srcs
SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(SRCS:.c=.o)

MLX_DIR := minilibx-linux
MLX_REPO := https://github.com/42paris/minilibx-linux.git
MLX_LIB := $(MLX_DIR)/libmlx_Linux.a

# When set to 1, skip recloning minilibx on "make" (fast iterative builds).
# If skipped and the directory is missing, make will fail.
MLX_SKIP_CLONE ?= 0

PRINTF_DIR := incl/LibFT
PRINTF_LIB := $(PRINTF_DIR)/libft.a

CC := cc
CFLAGS := -Wall -Wextra -Werror -O2 -I. -Iincl -I$(MLX_DIR) -I$(PRINTF_DIR)
LDFLAGS :=
LDLIBS := -L$(MLX_DIR) -lmlx_Linux -L$(PRINTF_DIR) -lft -lXext -lX11 -lm -lz -lbsd

all: $(MLX_LIB) $(PRINTF_LIB) $(NAME)

$(NAME): $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) $(LDLIBS) -o $@

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c incl/fractol.h $(MLX_DIR)/mlx.h
	$(CC) $(CFLAGS) -c $< -o $@

$(MLX_DIR)/mlx.h:
	@if [ "$(MLX_SKIP_CLONE)" = "1" ]; then \
		if [ ! -d $(MLX_DIR) ]; then \
			echo "Error: $(MLX_DIR) missing and MLX_SKIP_CLONE=1 set"; exit 1; \
		fi; \
		echo "Skipping minilibx clone (MLX_SKIP_CLONE=1)"; \
	else \
		rm -rf $(MLX_DIR) || true; \
		git clone --depth=1 $(MLX_REPO) $(MLX_DIR); \
	fi

$(MLX_LIB): $(MLX_DIR)/mlx.h
	$(MAKE) -C $(MLX_DIR)

$(PRINTF_LIB):
	$(MAKE) -C $(PRINTF_DIR)

clean:
	$(RM) $(OBJS)
	-$(MAKE) -C $(MLX_DIR) clean 2>/dev/null || true
	-$(MAKE) -C $(PRINTF_DIR) clean 2>/dev/null || true
	-@rm -rf $(MLX_DIR)

fclean: clean
	$(RM) $(NAME)
	-@rm -rf $(MLX_DIR)

re: fclean all

.PHONY: all clean fclean re