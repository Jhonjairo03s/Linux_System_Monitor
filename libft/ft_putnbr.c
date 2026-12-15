#include "../inc/libft.h"

void	ft_putnbr(int nbr)
{
	ssize_t	bytes_write;

	if (nbr > 9)
		ft_putnbr(nbr / 10);
	bytes_write = write(STDOUT_FILENO, &"0123456789"[nbr % 10], 1);
	if (bytes_write == -1)
		ft_perror("Error write ft_putnbr");
}
