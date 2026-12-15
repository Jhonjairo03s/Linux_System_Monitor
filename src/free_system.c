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
	//free(system->uptime);
	//system->uptime = NULL;
	free(system->time_uptime);
	system->time_uptime = NULL;
	free(system->load_average);
	system->load_average = NULL;
}
