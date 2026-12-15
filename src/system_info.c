#include "../inc/system_info.h"
#include "../inc/libft.h"

static char	*hostname(const char *pathname)
{
	char		buffer[BUFFER_SIZE];
	char		*hostname;
	ssize_t		n;
	int			fd;

	if ((fd = open(pathname, O_RDONLY)) < 0)
	{
		ft_perror("Error open hostname");
		return (NULL);
	}
	n = read(fd, buffer, BUFFER_SIZE - 1);
	if (n < 0)
	{
		ft_perror("Error read hostname");
		close(fd);
		return (NULL);
	}
	buffer[n] = '\0';
	// Copia buffer (stack) al heap para que sobreviva al retorno
	hostname = ft_strdup(buffer);
	if (hostname == NULL)
	{
		close(fd);
		return (NULL);
	}
	close(fd);
	return (hostname);
}

static char	*operating_system(const char *pathname)
{
	char	buffer[BUFFER_SIZE];
	char	*os;
	char	*result;
	char	*end;
	ssize_t	n;
	int		fd;

	if ((fd = open(pathname, O_RDONLY)) < 0)
	{
		ft_perror("Error open os");
		return (NULL);
	}
	n = read(fd, buffer, BUFFER_SIZE - 1);
	if (n < 0)
	{
		ft_perror("Error read os");
		close(fd);
		return (NULL);
	}
	buffer[n] = '\0';
	result = ft_strstr(buffer, "PRETTY_NAME=");
	if (result == NULL)
	{
		close(fd);
		return (NULL);
	}
	// 34 = comilla doble
	while (*result != '\0' && *result != 34 && *result != '\n')
		result++;
	if (*result == 34)
		result++;
	end = result;
	while (*end != '\0' && *end != 34 && *end != '\n')
		end++;
	*end = '\0';
	os = ft_strdup(result);
	if (os == NULL)
		return (NULL);
	close(fd);
	return (os);
}

static char	*kernel(const char *pathname)
{
	char	buffer[BUFFER_SIZE];
	char	*kernel;
	ssize_t	n;
	int		fd;

	if ((fd = open(pathname, O_RDONLY)) < 0)
	{
		ft_perror("Error open kernel");
		return (NULL);
	}
	n = read(fd, buffer, BUFFER_SIZE - 1);
	if (n < 0)
	{
		ft_perror("Error read kernel");
		close(fd);
		return (NULL);
	}
	buffer[n] = '\0';
	kernel = ft_strdup(buffer);
	if (kernel == NULL)
	{
		close(fd);
		return (NULL);
	}
	close(fd);
	return (kernel);
}

static char	*architecture(void)
{
	struct utsname	info;
	char			*ar;
	int				ret;

	ret = uname(&info);
	if (ret == -1)
	{
		ft_perror("Error uname");
		return (NULL);
	}
	ar = ft_strdup(info.machine);
	if (ar == NULL)
		return (NULL);
	return (ar);
}

static int	logical_cpus(const char *pathname)
{
	char	buffer[BUFFER_SIZE];
	char	*info_cpu;
	char	*temp;
	char	*cursor;
	ssize_t	n;
	size_t	total;
	int		count;
	int		fd;

	if ((fd = open(pathname, O_RDONLY)) < 0)
	{
		ft_perror("Error open cpus");
		return (-1);
	}
	info_cpu = NULL;
	total = 0;
	// read dinamico
	while ((n = read(fd, buffer, BUFFER_SIZE)) > 0)
	{
		// Conserva info_cpu intacto si realloc falla para poder liberarlo
		temp = realloc(info_cpu, total + n + 1);
		if (temp == NULL)
		{
			free(temp);
			close(fd);
			return (-1);
		}
		info_cpu = temp;
		ft_memcpy(info_cpu + total, buffer, n);
		total = total + n;
		info_cpu[total] = '\0';
	}
	if (n < 0)
	{
		ft_perror("Error read cpus");
		free(info_cpu);
		close(fd);
		return (-1);
	}
	count = 0;
	// Se usa cursor para no perder el puntero base info_cpu
	cursor = info_cpu;
	while (cursor != NULL && *cursor != '\0')
	{
		// Cuenta solo "processor" al inicio de línea seguido de separador
		if ((cursor == info_cpu || *(cursor - 1) == '\n') 
				&& ft_strncmp(cursor, "processor", ft_strlen("processor")) == 0
				&& (cursor[9] == ' ' || cursor[9] == '\t' || cursor[9] == ':'))
			count++;
		cursor++;
	}
	// Bloque completo de realloc
	free(info_cpu);
	close(fd);
	return (count);
}

static t_uptime	*uptime(const char *pathname)
{
	char		buffer[BUFFER_SIZE];
	t_uptime	*t;
	char		*uptime;
	char		*cursor;
	long long	total;
	ssize_t		n;
	int			fd;

	if ((fd = open(pathname, O_RDONLY)) < 0)
	{
		ft_perror("Error open uptime");
		return (NULL);
	}
	n = read(fd, buffer, BUFFER_SIZE - 1);
	if (n < 0)
	{
		ft_perror("Error read uptime");
		close(fd);
		return (NULL);
	}
	buffer[n] = '\0';
	uptime = ft_strdup(buffer);
	if (uptime == NULL)
	{
		close(fd);
		return (NULL);
	}

	cursor = uptime;
	while (*cursor != 32 && *cursor != '\0')
		cursor++;
	*cursor = '\0';

	total = (long long)(atof(uptime) + 0.5);
	free(uptime);
	t = malloc(sizeof(t_uptime));
	if (t == NULL)
	{
		close(fd);
		return (NULL);
	}
	init_uptime(t);
	t->hour = (int)(total / 3600);
	t->minute = (int)((total % 3600) / 60);
	t->second = (int)(total % 60);

	close(fd);
	return (t);
}

static char	*average(const char *pathname)
{
	char	buffer[BUFFER_SIZE];
	char	*average;
	char	*cursor;
	ssize_t	n;
	int		fd;

	if ((fd = open(pathname, O_RDONLY)) < 0)
	{
		ft_perror("Error open load average");
		return (NULL);
	}
	n = read(fd, buffer, BUFFER_SIZE - 1);
	if (n < 0)
	{
		ft_perror("Error read load average");
		close(fd);
		return (NULL);
	}
	buffer[n] = '\0';
	average = ft_strdup(buffer);
	if (average == NULL)
	{
		close(fd);
		return (NULL);
	}
	cursor = average;
	while (*cursor != 47 && *cursor != '\0')
	{
		if (*cursor == 47)
			break ;
		cursor++;
	}
	if (cursor - average >= 2)
		cursor = cursor - 2;
	*cursor = '\0';
	close(fd);
	return (average);
}

t_system	system_information(void)
{
	t_system	system;
	const char	*path;

	init_system(&system);
	path = "/etc/hostname";
	system.hostname = hostname(path);
	if (system.hostname == NULL)
	{
		system.err = 1;
		return (system);
	}

	path = "/etc/os-release";
	system.os = operating_system(path);
	if (system.os == NULL)
	{
		system.err = 1;
		return (system);
	}

	path = "/proc/sys/kernel/osrelease";
	system.kernel = kernel(path);
	if (system.kernel == NULL)
	{
		system.err = 1;
		return (system);
	}

	system.architecture = architecture();
	if (system.architecture == NULL)
	{
		system.err = 1;
		return (system);
	}

	path = "/proc/cpuinfo";
	system.cpus = logical_cpus(path);
	if (system.cpus == -1)
	{
		system.err = 1;
		return (system);
	}

	path = "/proc/uptime";
	system.time_uptime = uptime(path);
	if (system.time_uptime == NULL)
	{
		system.err = 1;
		return (system);
	}

	path = "/proc/loadavg";
	system.load_average = average(path);
	if (system.load_average == NULL)
	{
		system.err = 1;
		return (system);
	}

	return (system);
}
