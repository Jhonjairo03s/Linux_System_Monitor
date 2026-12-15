#include "../inc/libft.h"

void	*ft_memcpy(void *dest, const void *origen, size_t nbr)
{
	unsigned char			*d;
	const unsigned char		*o;
	size_t					counter;

	d = (unsigned char *)dest;
	o = (const unsigned char *)origen;
	counter = 0;
	if (dest == origen)
		return (dest);
	while (counter < nbr)
	{
		d[counter] = o[counter];
		counter++;
	}
	return (dest);
}
