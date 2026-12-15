#include "../inc/libft.h"

char	*ft_strdup(const char *str)
{
	int		len;
	int		index;
	char	*copy;

	index = 0;
	len = ft_strlen(str);
	copy = malloc(sizeof(char) * (len + 1));
	if (copy == NULL)
		return (NULL);
	while (str[index] != '\0')
	{
		copy[index] = str[index];
		index++;
	}
	copy[index] = '\0';
	return (copy);
}
