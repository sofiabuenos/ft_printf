/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_text.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sobueno <sobueno@student.42porto.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:40:08 by sobueno           #+#    #+#             */
/*   Updated: 2026/12/03 10:22:29 by sobueno          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_char(va_list *ap, char spec)
{
	unsigned char	c;

	if (spec == '%')
		return (write(1, "%", 1));
	c = va_arg(*ap, int);
	return (write(1, &c, 1));
}

int	ft_print_str(va_list *ap, char spec)
{
	size_t			len;
	char			*s;

	(void)spec;
	s = va_arg(*ap, char *);
	if (!s)
		return (write(1, "(null)", 6));
	len = ft_strlen(s);
	return (write(1, s, len));
}
