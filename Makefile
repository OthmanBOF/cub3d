NAME    = cub3D
BONUS   = cub3D_bonus

CC      = cc
CFLAGS  =  -Wall -Wextra -fsanitize=address -g #-Werror

MLX     = -lmlx -framework OpenGL -framework AppKit

GLFW_DIR = /mnt/homes/$(USER)/.brew/opt/glfw

GLFW =  -L$(GLFW_DIR)/lib -lglfw \
	   -ldl -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo

SRCS    =	mand/cub3d.c mand/raycasting/ft_helpers5.c mand/raycasting/ft_helpers4.c mand/raycasting/ft_helpers3.c mand/raycasting/ft_helpers2.c \
			mand/raycasting/dda.c  mand/raycasting/helpers.c mand/parsing/helpers.c\
			mand/parsing/get_next_line.c mand/parsing/utils1.c  mand/parsing/parsing.c \
			mand/parsing/utils2.c mand/parsing/utils3.c mand/parsing/read_file.c mand/parsing/utils5.c\
			mand/parsing/parse_map.c mand/parsing/parse_map2.c mand/parsing/parse_map3.c mand/raycasting/events.c \
			mand/parsing/parse_map4.c mand/parsing/parse_map5.c mand/parsing/utils4.c mand/raycasting/rendring.c mand/raycasting/ray_casting.c \
			mand/utils/ft_split.c mand/utils/ft_memcpy.c mand/parsing/textures_padding.c mand/parsing/tex_padding_helper.c \
			mand/parsing/check_neighbors.c
BSRCS = bonus/raycasting/ft_helpers4.c bonus/raycasting/ft_helpers3.c bonus/raycasting/ft_helpers2.c  bonus/cub3d_bonus.c bonus/parsing/door_shit_bonus.c \
		bonus/parsing/get_next_line_bonus.c bonus/parsing/utils1_bonus.c bonus/parsing/parsing_bonus.c \
		bonus/parsing/utils2_bonus.c bonus/parsing/utils3_bonus.c bonus/parsing/read_file_bonus.c bonus/parsing/utils5_bonus.c \
		bonus/parsing/parse_map_bonus.c bonus/parsing/parse_map2_bonus.c bonus/parsing/parse_map3_bonus.c bonus/raycasting/events_bonus.c \
		bonus/parsing/parse_map4_bonus.c bonus/parsing/parse_map5_bonus.c bonus/parsing/utils4_bonus.c bonus/raycasting/rendring_bonus.c \
		bonus/raycasting/ray_casting_bonus.c bonus/utils/ft_split_bonus.c bonus/utils/ft_memcpy_bonus.c bonus/parsing/textures_padding_bonus.c \
		bonus/parsing/tex_padding_helper_bonus.c bonus/parsing/init_struct_bonus.c bonus/raycasting/helpers_bonus.c bonus/parsing/helpers_bonus.c\
		bonus/parsing/delete_open_bonus.c bonus/parsing/swords_bonus.c bonus/raycasting/dda.c bonus/raycasting/map.c bonus/raycasting/ft_helpers5.c \
		bonus/parsing/check_neighbors_bonus.c

OBJS    = $(SRCS:.c=.o)
BOBJS    = $(BSRCS:.c=.o)

HEADER = mand/cub3d.h
BHEADER = bonus/cub3d_bonus.h

all: $(NAME)

bonus:$(BONUS)

$(NAME): $(OBJS) machi/libmlx42.a $(HEADER)
	$(CC) $(CFLAGS) $(OBJS) machi/libmlx42.a $(GLFW) -lm -o $(NAME)

$(BONUS): $(BOBJS) machi/libmlx42.a $(BHEADER)
	$(CC) $(CFLAGS) $(BOBJS) machi/libmlx42.a $(GLFW) -lm -o $(BONUS)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

# bonus%.o: /bonus%.c $(BHEADER)
# 	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(BOBJS)

fclean: clean
	rm -f $(NAME) $(BONUS)

re: fclean all
