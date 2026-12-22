/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_loop.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psmolin <psmolin@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 00:45:54 by psmolin           #+#    #+#             */
/*   Updated: 2026/12/22 13:32:17 by psmolin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <errno.h>
#include <time.h>

#define TARGET_FPS 30
#define FRAME_INTERVAL_NS (1000000000L / TARGET_FPS)

static void	ft_limit_fps(struct timespec frame_start)
{
	struct timespec	now;
	struct timespec	remaining;
	long			elapsed_ns;

	if (clock_gettime(CLOCK_MONOTONIC, &now) == -1)
	{
		perror("clock_gettime");
		return ;
	}
	elapsed_ns = (now.tv_sec - frame_start.tv_sec) * 1000000000L
		+ now.tv_nsec - frame_start.tv_nsec;
	if (elapsed_ns >= FRAME_INTERVAL_NS)
		return ;
	remaining.tv_sec = 0;
	remaining.tv_nsec = FRAME_INTERVAL_NS - elapsed_ns;
	while (nanosleep(&remaining, &remaining) == -1)
	{
		if (errno != EINTR)
		{
			perror("nanosleep");
			return ;
		}
	}
}

static void	ft_update_state(t_gs *game)
{
	if (game->state == STATE_HERO || game->state == STATE_ENEMIES)
	{
		game->turn = ft_lerp(game->turn, 1.0f, GAME_LERP);
		if (game->turn >= 0.99f)
		{
			game->turn = 1.0f;
			if (game->state == STATE_ENEMIES)
				game->state = STATE_CALC2;
			else if (game->state == STATE_HERO)
			{
				game->steps++;
				ft_update_count(game);
				game->state = STATE_CALC;
			}
		}
	}
	else if (game->state == STATE_CALC2)
		game->state = STATE_IDLE;
}

int	ft_update(t_gs *game)
{
	struct timespec	frame_start;

	if (game->state == STATE_FINAL)
		return (0);
	if (clock_gettime(CLOCK_MONOTONIC, &frame_start) == -1)
	{
		perror("clock_gettime");
		return (0);
	}
	ft_update_state(game);
	ft_update_objs(game);
	ft_update_exit(game);
	ft_update_enemies(game);
	ft_update_hero(game);
	ft_update_end(game);
	ft_override_images(&game->img.render_sm, &game->img.bg, mk_vec(0, 0), 0);
	ft_cover_images(&game->img.render_sm, &game->img.decor, mk_vec(0, 0), 0);
	ft_cover_images(&game->img.render_sm, &game->img.en, mk_vec(0, 0), 0);
	ft_cover_images(&game->img.render_sm, &game->img.fg, mk_vec(0, 0), 0);
	ft_scale_image_ca(&game->img.render_sm, &game->img.render);
	mlx_put_image_to_window(game->mlx, game->window,
		game->img.render.src, 0, 0);
	ft_limit_fps(frame_start);
	return (0);
}
