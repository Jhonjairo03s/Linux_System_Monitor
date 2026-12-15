#include "inc/libft.h"
#include "inc/system_info.h"

int	main(int argc, char **argv)
{
	const char	*buf;
	t_system	system;

	if (argc < 2)
	{
		buf = "Error main\n";
		write(STDERR_FILENO, buf, ft_strlen(buf));
		return (1);
	}
	if (argc == 2 && ft_strcmp(argv[1], "prueba") == 0)
	{
		system = system_information();
		write_system(system);
		free_system(&system);
	}
	return (0);
}
