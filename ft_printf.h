/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sobueno <sobueno@student.42porto.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:58:41 by sobueno           #+#    #+#             */
/*   Updated: 2026/12/03 10:58:09 by sobueno          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include "libft/libft.h"

# define BASE_HEX_LOW "0123456789abcdef"
# define BASE_HEX_UP "0123456789ABCDEF"
# define BASE_DEC "0123456789"

typedef int	(*t_handler)(va_list *, char);

typedef struct s_entry
{
	char		spec;
	t_handler	handler;
}	t_entry;

int	ft_printf(const char *format, ...);
int	ft_print_char(va_list *ap, char spec);
int	ft_print_str(va_list *ap, char spec);
int	ft_print_int(va_list *ap, char spec);
int	ft_print_uint(va_list *ap, char spec);
int	ft_print_ptr(va_list *ap, char spec);
int	ft_putunbr_base(unsigned long nb, char *base);

#endif
