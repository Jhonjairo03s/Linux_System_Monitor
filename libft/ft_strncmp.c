#include "../inc/libft.h"

int	ft_strncmp(const char *str1, const char *str2, size_t nbr)
{
	size_t	index;

	index = 0;
	while (index < nbr && (str1[index] != '\0' || str2[index] != '\0'))
	{
		if (str1[index] != str2[index])
			return ((unsigned char)str1[index] - (unsigned char)str2[index]);
		index++;
	}
	return (0);
}
