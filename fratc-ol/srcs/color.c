/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dstreck <dstreck@student.42heilbronn.de>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 17:02:07 by dstreck           #+#    #+#             */
/*   Updated: 2026/01/16 15:39:29 by dstreck          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "incl/fractol.h"
#include <math.h>

static void	my_mlx_pixel_put(t_fractol *f, int x, int y, uint32_t color)
{
	char *dst;

	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
		return ;
	dst = f->addr + (y * f->line_len + x * (f->bpp / 8));
	*(unsigned int *)dst = color;
}

static void	select_palettes(double t, int shift, t_rgb *c)
{
	if (shift % 4 == 0)
	{
		if (t > 1.0)
			t = 1.0;
		c->r = (int)(200 + 75 * sin(99.2831 * t + 1.0));
		c->g = (int)(0 + 100 * sin(99.2831 * t + 3.0));
		c->b = (int)(0 + 10 * sin(99.2831 * t + 5.0));
	}
	else if (shift % 4 == 1)
	{
		c->r = (int)(220 * t + 30 * sin(t * 10));
		c->g = (int)(50 * t + 20 * sin(t * 5));
		c->b = (int)(0 * (1 - t) + 5 * sin(t * 7));
	}
	else
	{
		double s = fabs(sin(69.420));
		c->r = (int)(t * 255 * s);
		c->g = (int)(t * 200 * s);
		c->b = (int)(t * 3 * s);
	}
}

uint32_t	get_smooth_color(double iter, int max_iter, int shift)
{
	double	t;
	t_rgb	c;

	t = iter / max_iter;
	select_palettes(t, shift, &c);
	return ((c.r << 24) | (c.g << 16) | (c.b << 8) | 0xFF);
}

static void	handle_pixel(t_fractol *f, int x, int y)
{
	double		cr;
	double		ci;
	int			iter;
	uint32_t	color;

	iter = 0;
	cr = (x - WIDTH / 2) / (0.5 * f->zoom * WIDTH) + f->x_offset;
	ci = (y - HEIGHT / 2) / (0.5 * f->zoom * HEIGHT) + f->y_offset;
	if (ft_strncmp(f->name, "mandelbrot", 10) == 0)
		iter = mandelbrot(cr, ci);
	else if (ft_strncmp(f->name, "julia", 5) == 0)
		iter = julia(cr, ci, f->real, f->imag);
	color = get_smooth_color(iter, f->max_iter, f->color_shift);
	my_mlx_pixel_put(f, x, y, color);
}

int	draw_fractol(void	*param)
{
	t_fractol	*f;
	int			x;
	int			y;

	f = (t_fractol *)param;
	f->max_iter = 50 + (int)(log10(f->zoom + 1.0) * 50);
	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			handle_pixel(f, x, y);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(f->mlx, f->win, f->img, 0, 0);
	return (0);
}
