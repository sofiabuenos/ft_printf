/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_num.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sobueno <sobueno@student.42porto.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:40:08 by sobueno           #+#    #+#             */
/*   Updated: 2026/12/07 13:07:14 by sobueno          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_int(va_list *ap, char spec)
{
	int		count;
	long	nbr;

	(void)spec;
	count = 0;
	nbr = (long)va_arg(*ap, int);
	if (nbr < 0)
	{
		write(1, "-", 1);
		nbr *= -1;
		count++;
	}
	count += ft_putunbr_base(nbr, BASE_DEC);
	return (count);
}

int	ft_print_uint(va_list *ap, char spec)
{
	if (spec == 'u')
		return (ft_putunbr_base(va_arg(*ap, unsigned int), BASE_DEC));
	if (spec == 'x')
		return (ft_putunbr_base(va_arg(*ap, unsigned int), BASE_HEX_LOW));
	if (spec == 'X')
		return (ft_putunbr_base(va_arg(*ap, unsigned int), BASE_HEX_UP));
	return (0);
}

int	ft_print_ptr(va_list *ap, char spec)
{
	void	*p;

	(void)spec;
	p = va_arg(*ap, void *);
	if (!p)
		return (write(1, "(nil)", 5));
	write(1, "0x", 2);
	return (ft_putunbr_base((unsigned long)p,
			BASE_HEX_LOW) + 2);
}

int	ft_putunbr_base(unsigned long nb, char *base)
{
	int				count;
	unsigned int	base_len;

	count = 0;
	base_len = ft_strlen(base);
	if (nb >= base_len)
	{
		count += ft_putunbr_base((nb / base_len), base);
		nb = nb % base_len;
	}
	count += write(1, &base[nb], 1);
	return (count);
}
