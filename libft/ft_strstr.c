#include "../inc/libft.h"

char	*ft_strstr(const char *haystack, const char *needle)
{
	const char	*temp_h;
	const char	*temp_n;

	if (*needle == '\0')
		return ((char *)haystack);

	while (*haystack != '\0')
	{
		temp_h = haystack;
		temp_n = needle;
		// Mientras los caracteres coincidan y no lleguemos al final de la subcadena
		while (*temp_h != '\0' && *temp_n != '\0' && *temp_h == *temp_n)
		{
			temp_h++;
			temp_n++;
		}
		// Si temp_n llega al final, hemos encontrado la coincidencia
		if (*temp_n == '\0')
			return ((char *)haystack); // Retornamos la posición actual de haystack
		haystack++;
	}
	return (NULL);
}
