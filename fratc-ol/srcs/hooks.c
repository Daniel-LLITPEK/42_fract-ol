/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dstreck <dstreck@student.42heilbronn.de>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 15:45:37 by dstreck           #+#    #+#             */
/*   Updated: 2026/01/16 15:31:39 by dstreck          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "incl/fractol.h"

int	key_hook(int keycode, void *param)
{
	t_fractol *f = (t_fractol *)param;
	if (keycode == XK_Escape)
	{
		if (f->img)
			mlx_destroy_image(f->mlx, f->img);
		if (f->win)
			mlx_destroy_window(f->mlx, f->win);
		if (f->mlx)
			mlx_destroy_display(f->mlx);
		free(f->mlx);
		exit(0);
	}
	else if (keycode == XK_Up)
		f->y_offset -= 0.1 / f->zoom;
	else if (keycode == XK_Down)
		f->y_offset += 0.1 / f->zoom;
	else if (keycode == XK_Left)
		f->x_offset -= 0.1 / f->zoom;
	else if (keycode == XK_Right)
		f->x_offset += 0.1 / f->zoom;
	else if (keycode == 'c')
		f->color_shift = (f->color_shift + 1) % 3;
	draw_fractol(f);
	return (0);
}

int	mouse_hook(int button, int x, int y, void *param)
{
	t_fractol *f = (t_fractol *)param;
	double prev_zoom = f->zoom;
	double scale;

	if (button == 4)
		f->zoom *= 1.2;
	else if (button == 5)
		f->zoom /= 1.2;
	else
		return (0);
	scale = 1.0 / (f->zoom * 0.5 * WIDTH);
	f->x_offset += (x - WIDTH / 2) * (1.0 / (0.5 * prev_zoom * WIDTH) - scale);
	f->y_offset += (y - HEIGHT / 2) * (1.0 / (0.5 * prev_zoom * HEIGHT) - scale);
	draw_fractol(f);
	return (0);
}

void	setup_hooks(t_fractol *f)
{
	mlx_key_hook(f->win, key_hook, f);
	mlx_mouse_hook(f->win, mouse_hook, f);
	mlx_loop_hook(f->mlx, draw_fractol, f);
}
