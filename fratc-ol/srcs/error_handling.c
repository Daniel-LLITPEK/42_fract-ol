/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dstreck <dstreck@student.42heilbronn.de>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 15:33:41 by dstreck           #+#    #+#             */
/*   Updated: 2026/01/16 15:23:39 by dstreck          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "incl/fractol.h"
#include <stdlib.h>

void	err_handle(t_fractol *f)
{
	if (f && f->mlx && f->win)
		mlx_destroy_window(f->mlx, f->win);
	ft_printf("Usage:\n");
	ft_printf("./fractol mandelbrot\n");
	ft_printf("./fractol julia <Real num> <Img num>\n");
	ft_printf("./fractol burning_ship\n");
	exit(1);
}
