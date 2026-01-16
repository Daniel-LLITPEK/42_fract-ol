/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dstreck <dstreck@student.42heilbronn.de>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 15:45:37 by dstreck           #+#    #+#             */
/*   Updated: 2026/01/16 15:31:39 by dstreck          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "incl/fractol.h"
#include <stdlib.h>

static void	parse_args(int ac, char **av, t_fractol *f)
{
	if (ft_strncmp(av[1], "julia", 5) == 0)
	{
		if (ac != 4 || !float_valid(av[2]) || !float_valid(av[3]))
			err_handle(f);
		f->real = atof(av[2]);
		f->imag = atof(av[3]);
	}
	else if (ft_strncmp(av[1], "mandelbrot", 11) == 0 && ac == 2)
		;
	else if (ft_strncmp(av[1], "burning_ship", 12) == 0 && ac == 2)
		;
	else
		err_handle(f);
}

int	main(int ac, char **av)
{
	t_fractol	f;

	if (ac < 2)
		err_handle(NULL);
	init(&f, av[1]);
	parse_args(ac, av, &f);
	setup_hooks(&f);
	draw_fractol(&f);

	/* If VALGRIND_TEST is set, clean up and exit after one frame (useful for leak checks) */
	if (getenv("VALGRIND_TEST"))
	{
		if (f.img)
			mlx_destroy_image(f.mlx, f.img);
		if (f.win)
			mlx_destroy_window(f.mlx, f.win);
		if (f.mlx)
			mlx_destroy_display(f.mlx);
		free(f.mlx);
		return (0);
	}

	mlx_loop(f.mlx);
	return (0);
}
