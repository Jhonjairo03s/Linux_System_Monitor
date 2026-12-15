#ifndef LIBFT_H
# define LIBFT_H

# include <stddef.h>
# include <stdlib.h>
# include <stdlib.h>
# include <unistd.h>
# include "error_errno.h"

void	ft_putnbr(int nbr);
size_t	ft_strlen(const char *str);
int		ft_strcmp(const char *str1, const char *str2);
int		ft_strncmp(const char *str1, const char *str2, size_t nbr);
char	*ft_strdup(const char *str);
char	*ft_strstr(const char *haystack, const char *needle);
void	*ft_memcpy(void *dest, const void *origen, size_t nbr);

#endif
