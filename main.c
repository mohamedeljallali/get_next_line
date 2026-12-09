#include "get_next_line.h"
#include "stdio.h"
#include "fcntl.h"

int	main(int ac, char **av)
{
	int fd = open("file.txt", O_RDONLY);
	char *s;
	int i = atoi(av[1]);

	while (i-- > 0)
	{
		s = get_next_line(fd);
		printf("%s", s);
		free(s);
	}
	// s = get_next_line(fd);
	// printf("%s", s);
	// free(s);
	// s = get_next_line(fd);
	// printf("%s", s);
	// free(s);
	return (0);
}