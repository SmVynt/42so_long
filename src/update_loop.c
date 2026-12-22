/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_loop.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: psmolin <psmolin@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 00:45:54 by psmolin           #+#    #+#             */
/*   Updated: 2025/05/23 04:00:49 by psmolin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <errno.h>
#include <math.h>
#include <time.h>

#define FPS_CAP 60L
#define FRAME_INTERVAL_NS (1000000000L / FPS_CAP)

static void	ft_limit_fps(t_gs *game)
{
	static struct timespec	next_frame;
	static int				initialized;
	struct timespec			now;
	struct timespec			delay;

	if (clock_gettime(CLOCK_MONOTONIC, &now) == -1)
		ft_exit_error("FPS limiter clock failed", game);
	if (!initialized)
	{
		next_frame = now;
		initialized = 1;
		return ;
	}
	next_frame.tv_nsec += FRAME_INTERVAL_NS;
	if (next_frame.tv_nsec >= 1000000000L)
	{
		next_frame.tv_sec++;
		next_frame.tv_nsec -= 1000000000L;
	}
	if (now.tv_sec > next_frame.tv_sec || (now.tv_sec == next_frame.tv_sec
			&& now.tv_nsec > next_frame.tv_nsec))
	{
		next_frame = now;
		return ;
	}
	delay.tv_sec = next_frame.tv_sec - now.tv_sec;
	delay.tv_nsec = next_frame.tv_nsec - now.tv_nsec;
	if (delay.tv_nsec < 0)
	{
		delay.tv_sec--;
		delay.tv_nsec += 1000000000L;
	}
	while (nanosleep(&delay, &delay) == -1)
	{
		if (errno != EINTR)
			ft_exit_error("FPS limiter sleep failed", game);
	}
}

static double	ft_clamp_dt(t_gs *game)
{
	double	dt;

	dt = game->mlx->delta_time;
	if (dt <= 0.0 || dt > 0.1)
		dt = 1.0 / ANIM_REF_FPS;
	return (dt);
}

static void	ft_update_state(t_gs *game, double dt)
{
	float	alpha;

	if (game->state == STATE_HERO || game->state == STATE_ENEMIES)
	{
		alpha = 1.0f - powf(1.0f - GAME_LERP, (float)(dt * ANIM_REF_FPS));
		game->turn = ft_lerp(game->turn, 1.0f, alpha);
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

void	ft_update(void *param)
{
	t_gs	*game;
	size_t	n;
	double	dt;

	game = (t_gs *)param;
	if (game->state == STATE_FINAL)
		return ;
	ft_limit_fps(game);
	dt = ft_clamp_dt(game);
	ft_update_state(game, dt);
	ft_update_objs(game, dt);
	ft_update_exit(game, dt);
	ft_update_enemies(game, dt);
	ft_update_hero(game, dt);
	ft_update_end(game);
	ft_override_images(&game->img.render_sm, &game->img.bg, mk_vec(0, 0), 0);
	ft_cover_images(&game->img.render_sm, &game->img.decor, mk_vec(0, 0), 0);
	ft_cover_images(&game->img.render_sm, &game->img.en, mk_vec(0, 0), 0);
	ft_cover_images(&game->img.render_sm, &game->img.fg, mk_vec(0, 0), 0);
	ft_scale_image_ca(&game->img.render_sm, &game->img.render);
	n = (size_t)game->img.render.w * (size_t)game->img.render.h * 4;
	ft_memcpy(game->screen->pixels, game->img.render.src->pixels, n);
}
