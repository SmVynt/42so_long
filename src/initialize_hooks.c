/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialize_hooks.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psmolin <psmolin@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 22:16:51 by psmolin           #+#    #+#             */
/*   Updated: 2025/05/23 02:27:09 by psmolin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#ifdef __linux__
#include <X11/keysym.h>
# define KEY_ESC XK_Escape
# define KEY_LEFT_WASD XK_a
# define KEY_LEFT_ARROW XK_Left
# define KEY_RIGHT_WASD XK_d
# define KEY_RIGHT_ARROW XK_Right
# define KEY_UP_WASD XK_w
# define KEY_UP_ARROW XK_Up
# define KEY_DOWN_WASD XK_s
# define KEY_DOWN_ARROW XK_Down
# define KEY_RESTART XK_r
#else
# define KEY_ESC 53
# define KEY_LEFT_WASD 0
# define KEY_LEFT_ARROW 123
# define KEY_RIGHT_WASD 2
# define KEY_RIGHT_ARROW 124
# define KEY_UP_WASD 13
# define KEY_UP_ARROW 126
# define KEY_DOWN_WASD 1
# define KEY_DOWN_ARROW 125
# define KEY_RESTART 15
#endif

static int	ft_key_press_hook(int keycode, t_gs *game)
{
	if (keycode == KEY_ESC)
		ft_exit_game(game);
	else if (keycode == KEY_LEFT_WASD || keycode == KEY_LEFT_ARROW)
	{
		game->hero.wish_x = -1;
		game->hero.flipped = 1;
	}
	else if (keycode == KEY_RIGHT_WASD || keycode == KEY_RIGHT_ARROW)
	{
		game->hero.wish_x = 1;
		game->hero.flipped = 0;
	}
	else if (keycode == KEY_UP_WASD || keycode == KEY_UP_ARROW)
	{
		game->hero.wish_y = -1;
	}
	else if (keycode == KEY_DOWN_WASD || keycode == KEY_DOWN_ARROW)
		game->hero.wish_y = 1;
	else if (keycode == KEY_RESTART)
		ft_restart(game);
	return (game->steps);
}

static int	ft_key_release_hook(int keycode, t_gs *game)
{
	if (keycode == KEY_LEFT_WASD || keycode == KEY_LEFT_ARROW)
	{
		game->hero.wish_x = 0;
		game->hero.wish_y = 0;
	}
	else if (keycode == KEY_RIGHT_WASD || keycode == KEY_RIGHT_ARROW)
	{
		game->hero.wish_x = 0;
		game->hero.wish_y = 0;
	}
	else if (keycode == KEY_UP_WASD || keycode == KEY_UP_ARROW)
	{
		game->hero.wish_x = 0;
		game->hero.wish_y = 0;
	}
	else if (keycode == KEY_DOWN_WASD || keycode == KEY_DOWN_ARROW)
	{
		game->hero.wish_x = 0;
		game->hero.wish_y = 0;
	}
	return (game->steps);
}

void	ft_createhooks(t_gs *game)
{
	mlx_hook(game->window, 2, 1L << 0, ft_key_press_hook, game);
	mlx_hook(game->window, 3, 1L << 1, ft_key_release_hook, game);
	mlx_hook(game->window, 17, 1L << 2, ft_exit_game, game);
	mlx_loop_hook(game->mlx, ft_update, game);
}
