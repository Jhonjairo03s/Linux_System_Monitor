#include "../inc/system_info.h"

void	free_system(t_system *system)
{
	free(system->hostname);
	system->hostname = NULL;
	free(system->os);
	system->os = NULL;
	free(system->kernel);
	system->kernel = NULL;
	free(system->architecture);
	system->architecture = NULL;
}
