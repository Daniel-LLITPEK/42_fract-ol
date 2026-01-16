/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dstreck <dstreck@student.42heilbronn.de>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 16:10:03 by dstreck           #+#    #+#             */
/*   Updated: 2026/01/16 15:23:39 by dstreck          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "incl/fractol.h"
#include <stdlib.h>

void	init(t_fractol *f, char *name)
{
	f->mlx = mlx_init();
	if (!f->mlx)
		exit(EXIT_FAILURE);
	f->win = mlx_new_window(f->mlx, WIDTH, HEIGHT, name);
	if (!f->win)
		exit(EXIT_FAILURE);
	f->img = mlx_new_image(f->mlx, WIDTH, HEIGHT);
	if (!f->img)
		exit(EXIT_FAILURE);
	f->addr = mlx_get_data_addr(f->img, &f->bpp, &f->line_len, &f->endian);
	f->zoom = 0.6;
	f->x_offset = -0.5;
	f->y_offset = 0.0;
	f->name = name;
	f->color_shift = 0;
}
