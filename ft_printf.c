/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sobueno <sobueno@student.42porto.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:58:41 by sobueno           #+#    #+#             */
/*   Updated: 2026/11/30 15:34:12 by sobueno          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static const t_entry handlers[] = {
	{'c', ft_print_char},
	{'s', ft_print_str},
	{'p', ft_print_ptr},
	{'d', ft_print_int},
	{'i', ft_print_int},
	{'u', ft_print_uint},
	{'x', ft_print_uint},
	{'X', ft_print_uint}
};

static int	ft_dispatch(va_list *ap, char spec)
{
	unsigned long	i;
	int				count;

	i = 0;
	count = 0;
	while (i < sizeof(handlers) / sizeof(handlers[0]))
	{
		if (handlers[i].spec == spec)
		{
			count = handlers[i].handler(ap, spec);
			return (count);
		}
		i++;
	}
	return (write(1, &spec, 1)); // ver como funciona na escola. testar "ola%" e "ola%y"
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		count;

	va_start(ap, format);
	count = 0;
	while (*format)
	{
		if (*format == '%' && *(format + 1))
		{
			format++;
			count += ft_dispatch(&ap, *format);
		}
		else
			count += write(1, format, 1);
		format++;
	}
	va_end(ap);
	return (count);
}

//int	main(void)
//{
//	ft_printf("ola%");
//	//printf("ola%");
//}
