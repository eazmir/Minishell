/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haitaabe <haitaabe@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 15:27:37 by haitaabe          #+#    #+#             */
/*   Updated: 2025/07/19 18:04:12 by haitaabe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

static int	ft_strlen_safe(const char *str)
{
	int	len;

	len = 0;
	while (str && str[len])
		len++;
	return (len);
}

static void	copy_strings(char *dest, const char *s1, const char *s2)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (s1 && s1[i])
	{
		dest[i] = s1[i];
		i++;
	}
	while (s2 && s2[j])
		dest[i++] = s2[j++];
	dest[i] = '\0';
}

char	*strjoin_and_free(char *s1, const char *s2)
{
	char	*new_str;
	int		len1;
	int		len2;

	if (!s1 && !s2)
		return (NULL);
	len1 = ft_strlen_safe(s1);
	len2 = ft_strlen_safe(s2);
	new_str = (char *)ft_malloc(len1 + len2 + 1, 1);
	if (!new_str)
		return (NULL);
	copy_strings(new_str, s1, s2);
	return (new_str);
}

char	*strjoin_and_free_char(char *s, char c)
{
	char	*new_str;
	int		len;
	int		i;

	len = ft_strlen_safe(s);
	new_str = (char *)ft_malloc(len + 2, 1);
	if (!new_str)
		return (NULL);
	i = 0;
	while (s && s[i])
	{
		new_str[i] = s[i];
		i++;
	}
	new_str[i++] = c;
	new_str[i] = '\0';
	return (new_str);
}
