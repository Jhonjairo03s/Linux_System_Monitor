#ifndef	SYSTEM_INFO_H
# define SYSTEM_INFO_H

# include <fcntl.h>
# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/utsname.h>
# include "error_errno.h"

# define BUFFER_SIZE 1024

typedef	struct s_system
{
	char	*hostname;
	char	*os;
	char	*kernel;
	char	*architecture;
	int		cpus;
	int		err;
}	t_system;

t_system	system_information(void);
void		init_system(t_system *system);
void		write_system(t_system system);
void		free_system(t_system *system);

#endif
