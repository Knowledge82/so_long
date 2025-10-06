NAME = so_long

CC = gcc
CFLAGS = -Wall -Wextra -Werror -I. -I$(MINILIBXDIR)
LDFLAGS = -L$(MINILIBXDIR) -lmlx -lXext -lX11 -lm -lbsd

SRCDIR = src
LIBFTDIR = libft
GNLDIR = get_next_line
FT_PRINTFDIR = ft_printf
MINILIBXDIR = minilibx

SRCS = $(wildcard $(SRCDIR)/*.c)
OBJS = $(SRCS:.c=.o)
LIBFT = $(LIBFTDIR)/libft.a
GNL = $(GNLDIR)/get_next_line.a
FT_PRINTF = $(FT_PRINTFDIR)/libftprintf.a
MINILIBX = $(MINILIBXDIR)/libmlx.a

all: $(NAME)

$(NAME): $(LIBFT) $(GNL) $(FT_PRINTF) $(MINILIBX) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(GNL) $(FT_PRINTF) $(MINILIBX) $(LDFLAGS) -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFTDIR)

$(GNL):
	$(MAKE) -C $(GNLDIR)

$(FT_PRINTF):
	$(MAKE) -C $(FT_PRINTFDIR)

$(MINILIBX):
	$(MAKE) -C $(MINILIBXDIR)

clean:
	$(MAKE) clean -C $(LIBFTDIR)
	$(MAKE) clean -C $(GNLDIR)
	$(MAKE) clean -C $(FT_PRINTFDIR)
	$(MAKE) clean -C $(MINILIBXDIR)
	rm -f $(OBJS)

fclean: clean
	$(MAKE) fclean -C $(LIBFTDIR)
	$(MAKE) fclean -C $(GNLDIR)
	$(MAKE) fclean -C $(FT_PRINTFDIR)
	$(MAKE) fclean -C $(MINILIBXDIR)
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
