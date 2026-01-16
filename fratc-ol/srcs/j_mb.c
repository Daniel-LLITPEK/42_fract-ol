/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   j_mb.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dstreck <dstreck@student.42heilbronn.de>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 15:31:29 by dstreck           #+#    #+#             */
/*   Updated: 2026/01/16 15:31:39 by dstreck          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "incl/fractol.h"

int	julia(double x, double y, double cre, double cim)
{
	int	max_iter;
	double	x_two;
	double	y_two;
	double	nx;
	double	ny;
	int		i;

	max_iter = 120;
	i = 0;
	while (i < max_iter)
	{
		x_two = x * x;
		y_two = y * y;
		if (x_two + y_two > 4.0)
			break ;
		nx = x_two - y_two + cre;
		ny = 2.0 * x * y + cim;
		x = nx;
		y = ny;
		i++;
	}
	return (i);
}

int	mandelbrot(double x, double y)
{
	double	zx;
	double	zy;
	double	radius;
	double	nx;
	int		i;

	i = 0;
	zx = 0.0;
	zy = 0.0;
	while (i < 128)
	{
		radius = zx * zx + zy * zy;
		if (radius > 4.0)
			break ;
		nx = zx * zx - zy * zy + x;
		zy = 2 * zx * zy + y;
		zx = nx;
		i++;
	}
	return (i);
}
