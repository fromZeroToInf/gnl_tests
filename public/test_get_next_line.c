#include "../tests.h"

/*
** get_next_line must return the same lines for EVERY BUFFER_SIZE.
** The expected lines are generated from the test files themselves:
** read the whole file and cut after every SEP (default '\n', see tests.h).
** So changing a test file or the separator needs no change here.
*/

static char	*read_file(char *path)
{
	static char	content[8192];
	int			fd;
	int			len;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (NULL);
	len = read(fd, content, sizeof(content) - 1);
	close(fd);
	if (len < 0)
		return (NULL);
	content[len] = '\0';
	return (content);
}

/* next expected line (including SEP) or NULL at the end */
static char	*next_expected(char *content, int *pos)
{
	char	*start = content + *pos;
	char	*sep;
	int		len;

	if (*start == '\0')
		return (NULL);
	sep = strchr(start, SEP);
	if (sep)
		len = sep - start + 1;
	else
		len = strlen(start);
	*pos += len;
	return (strndup(start, len));
}

static int	test_file(char *path, int *total)
{
	int		fd;
	char	*content;
	char	*exp;
	char	*line;
	int		pos = 0;
	int		count = 0;
	int		i = 0;
	char	*func = "get_next_line";

	content = read_file(path);
	fd = open(path, O_RDONLY);
	if (!content || fd < 0)
	{
		perror(path);
		return (0);
	}
	while (1)
	{
		exp = next_expected(content, &pos);
		line = get_next_line(fd);
		(*total)++;
		if ((!line && !exp) || (line && exp && strcmp(exp, line) == 0))
			count++;
		else
			print_details(func, path, exp ? exp : "NULL",
				line ? line : "NULL", i);
		free(line);
		if (!exp)
			break ;
		free(exp);
		i++;
	}
	close(fd);
	return (count);
}

int	main(void)
{
	char	*files[] = {
		"test_files/test_1.txt",
		"test_files/test_2.txt",
		"test_files/test_3.txt",
		"test_files/test_4.txt",
		"test_files/test_5.txt"};
	int		count = 0;
	int		total = 0;

	for (int i = 0; i < ARRAY_LEN(files); i++)
		count += test_file(files[i], &total);
	print_test("get_next_line", count, total);
	return (0);
}
