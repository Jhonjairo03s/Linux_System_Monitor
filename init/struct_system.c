#include "../inc/system_info.h"

void	init_system(t_system *system)
{
	system->hostname = NULL;
	system->os = NULL;
	system->kernel = NULL;
	system->architecture = NULL;
	system->err = 0;
	system->cpus = 0;
}
