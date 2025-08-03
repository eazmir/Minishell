/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa_custom.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haitaabe <haitaabe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 18:10:53 by haitaabe          #+#    #+#             */
/*   Updated: 2025/07/19 17:51:54 by haitaabe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	get_num_length(int n)
{
	int	len;

	len = 0;
	if (n <= 0)
		len++;
	while (n)
	{
		n /= 10;
		len++;
	}
	return (len);
}

static unsigned int	get_unsigned_num(int n, int *neg)
{
	unsigned int	num;

	*neg = 0;
	if (n < 0)
	{
		num = -n;
		*neg = 1;
	}
	else
		num = n;
	return (num);
}

char	*ft_itoa_custom(int n)
{
	unsigned int	num;
	int				len;
	int				neg;
	char			*str;

	num = get_unsigned_num(n, &neg);
	len = get_num_length(n);
	str = (char *)ft_malloc(len + 1, 1);
	if (!str)
		return (NULL);
	str[len] = '\0';
	while (len--)
	{
		str[len] = '0' + (num % 10);
		num /= 10;
	}
	if (neg)
		str[0] = '-';
	return (str);
}
