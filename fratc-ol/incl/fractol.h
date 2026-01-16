/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dstreck <dstreck@student.42heilbronn.de>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 16:50:48 by dstreck           #+#    #+#             */
/*   Updated: 2026/01/16 15:23:38 by dstreck          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef 	FRACTOL_H
# define	FRACTOL_H

# include "LibFT/libft.h"
# include <stdint.h>
# include "../minilibx-linux/mlx.h"
# include <X11/X.h>
# include <X11/keysym.h>

# define WIDTH 800
# define HEIGHT 600

typedef struct s_fractol
{
	char        *name;
	double      zoom;
	double      x_offset;
	double      y_offset;
	double      real;
	double      imag;
	int         max_iter;
	int         color_shift;
	void        *mlx;
	void        *win;
	void        *img;
	char        *addr;
	int         bpp;
	int         line_len;
	int         endian;
}               t_fractol;

typedef struct s_rgb
{
	int r;
	int g;
	int b;
}       t_rgb;

/* ***********************************COLOR********************************** */
uint32_t        get_smooth_color(double iter, int max_iter, int shift);
int             draw_fractol(void    *param);
int             key_hook(int keycode, void *param);
int             mouse_hook(int button, int x, int y, void *param);
/* ******************************ERROR-HANDLING****************************** */
void	err_handle(t_fractol *f);
/* **********************************HOOKS*********************************** */
void	setup_hooks(t_fractol *f);
/* ***********************************INIT*********************************** */
void	init(t_fractol *f, char *name);
/* *******************************JULIA-MaBrt******************************** */
int		julia(double x, double y, double cre, double cim);
int		mandelbrot(double x, double y);
/* **********************************UTILS*********************************** */
int		float_valid(const char *str);	

#endif