#include "../inc/system_info.h"
#include "../inc/libft.h"

void	write_system(t_system system)
{
	const char	*buf;

	buf = "\n===== System Information =====\n";
	write(STDOUT_FILENO, buf, ft_strlen(buf));

	buf = "Hostname: ";
	write(STDOUT_FILENO, buf, ft_strlen(buf));
	if (system.err == 1)
	{
		buf = "No information\n";
		write(STDERR_FILENO, buf, ft_strlen(buf));
		return ;
	}
	buf = system.hostname;
	write(STDOUT_FILENO, buf, ft_strlen(buf));

	buf = "OS: ";
	write(STDOUT_FILENO, buf, ft_strlen(buf));
	if (system.err == 1)
	{
		buf = "No information\n";
		write(STDERR_FILENO, buf, ft_strlen(buf));
		return ;
	}
	buf = system.os;
	write(STDOUT_FILENO, buf, ft_strlen(buf));
	write(STDOUT_FILENO, "\n", 1);

	buf = "Kernel: ";
	write(STDOUT_FILENO, buf, ft_strlen(buf));
	if (system.err == 1)
	{
		buf = "No information\n";
		write(STDERR_FILENO, buf, ft_strlen(buf));
		return ;
	}
	buf = system.kernel;
	write(STDOUT_FILENO, buf, ft_strlen(buf));

	buf = "Architecture: ";
	write(STDOUT_FILENO, buf, ft_strlen(buf));
	if (system.err == 1)
	{
		buf = "No information\n";
		write(STDERR_FILENO, buf, ft_strlen(buf));
		return ;
	}
	buf = system.architecture;
	write(STDOUT_FILENO, buf, ft_strlen(buf));
	write(STDOUT_FILENO, "\n", 1);

	buf = "Logical CPUs: ";
	write(STDOUT_FILENO, buf, ft_strlen(buf));
	if (system.err == 1)
	{
		buf = "No information\n";
		write(STDERR_FILENO, buf, ft_strlen(buf));
		return ;
	}
	ft_putnbr(system.cpus);
	write(STDOUT_FILENO, "\n", 1);

	buf = "Uptime: ";
	write(STDOUT_FILENO, buf, ft_strlen(buf));
	if (system.err == 1)
	{
		buf = "No information\n";
		write(STDERR_FILENO, buf, ft_strlen(buf));
		return ;
	}
	ft_putnbr(system.time_uptime->hour);
	write(STDOUT_FILENO, "h ", 2);
	ft_putnbr(system.time_uptime->minute);
	write(STDOUT_FILENO, "m ", 2);
	ft_putnbr(system.time_uptime->second);
	write(STDOUT_FILENO, "s", 1);
	write(STDOUT_FILENO, "\n", 1);

	buf = "Load Average: ";
	write(STDOUT_FILENO, buf, ft_strlen(buf));
	if (system.err == 1)
	{
		buf = "No information\n";
		write(STDERR_FILENO, buf, ft_strlen(buf));
		return ;
	}
	buf = system.load_average;
	write(STDOUT_FILENO, buf, ft_strlen(buf));

	buf = "\n=============================\n";
	write(STDOUT_FILENO, buf, ft_strlen(buf));
}
