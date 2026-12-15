#include "../inc/system_info.h"

void	init_system(t_system *system)
{
	system->hostname = NULL;
	system->os = NULL;
	system->kernel = NULL;
	system->architecture = NULL;
	system->cpus = 0;
	//system->uptime = NULL;
	system->load_average = NULL;
	system->err = 0;
}

void	init_uptime(t_uptime *uptime)
{
	uptime->hour = 0;
	uptime->minute = 0;
	uptime->second = 0;
}
