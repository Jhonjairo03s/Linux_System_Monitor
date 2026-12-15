#ifndef	SYSTEM_INFO_H
# define SYSTEM_INFO_H

# include <fcntl.h>
# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/utsname.h>
# include "error_errno.h"

# define BUFFER_SIZE 1024

typedef struct s_time_uptime
{
	int		hour;
	int		minute;
	int		second;
}	t_uptime;

typedef	struct s_system
{
	char		*hostname;
	char		*os;
	char		*kernel;
	char		*architecture;
	int			cpus;
	//char		*uptime;
	t_uptime	*time_uptime;
	char		*load_average;
	int			err;
}	t_system;

t_system	system_information(void);
void		init_system(t_system *system);
void		init_uptime(t_uptime *uptime);
void		write_system(t_system system);
void		free_system(t_system *system);

#endif
