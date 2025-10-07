CC = cc
CFLAGS = -Wall -Wextra -Werror -g
NAME = cub3D
LIBRARY = ./libft/libft.a
MINILIBX = ./minilibx-linux/libmlx.a
SRC = main.c \
      window.c \
      parsing.c \
      get_next_line.c \
      error_control.c \
      get_next_line_utils.c \
      raycast.c \
      raycast_2.c \
      pixels.c \
      movement.c \
      keys.c \
      menu_keys.c \
      rotation.c \
      jump.c \
      sprite_draw.c \
      floor_ceiling.c \
      sprite.c \
      frame.c
OBJS = $(SRC:.c=.o)
RM	= rm -rf

all: $(NAME)

$(LIBRARY):
	@make -C libft

$(MINILIBX):
	@make -C minilibx-linux

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJS) $(LIBRARY) $(MINILIBX)
	@$(CC) $(CFLAGS) $(OBJS) -L./libft -lft -L./minilibx-linux -lmlx -lX11 -lXext -lm -o $(NAME)

clean:
	@$(RM) $(OBJS)
	@make clean -C libft
	@make clean -C minilibx-linux

fclean: clean
	@$(RM) $(NAME)
	@make fclean -C libft
	@make clean -C minilibx-linux

re: fclean all

.PHONY: all clean fclean re