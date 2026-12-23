#include "../tests.h"

/*
** Alle Testdateien, bei jedem BUFFER_SIZE.
** gnl_read_until_nl liest ganze Bloecke, bis ein \n im rest steht oder EOF.
** Erwartung = Anfang der Datei mit der Laenge:
**   - kein \n in der Datei:  ganze Datei
**   - sonst: kleinste Anzahl ganzer Bloecke, die bis zum ersten \n reicht,
**            hoechstens die Dateilaenge
** Der zweite Aufruf muss dasselbe liefern (\n schon im rest bzw. EOF).
*/

static char	*read_file(char *path, int *len)
{
	static char	content[4096];
	int			fd;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (NULL);
	*len = read(fd, content, sizeof(content) - 1);
	close(fd);
	if (*len < 0)
		return (NULL);
	content[*len] = '\0';
	return (content);
}

static int	expected_len(char *content, int len)
{
	char	*nl = strchr(content, '\n');
	int		need;
	int		blocks;

	if (!nl)
		return (len);
	need = nl - content + 1;
	blocks = (need + BUFFER_SIZE - 1) / BUFFER_SIZE;
	if ((long)blocks * BUFFER_SIZE > len)
		return (len);
	return (blocks * BUFFER_SIZE);
}

static int	test_file(char *path, int calls)
{
	int		fd;
	char	*rest = NULL;
	char	*content;
	char	*exp;
	int		len;
	int		count = 0;
	char	*func = "gnl_read_until_nl";

	content = read_file(path, &len);
	fd = open(path, O_RDONLY);
	if (!content || fd < 0)
	{
		perror(path);
		return (0);
	}
	exp = strndup(content, expected_len(content, len));
	for (int i = 0; i < calls; i++)
	{
		rest = gnl_read_until_nl(fd, rest);
		if (!rest)
		{
			print_details(func, path, exp, "NULL", i);
			break ;
		}
		if (strcmp(exp, rest) == 0)
			count++;
		else
			print_details(func, path, exp, rest, i);
	}
	free(exp);
	free(rest);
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
	int		calls = 2;
	int		count = 0;
	int		total = ARRAY_LEN(files) * calls;
	char	*func = "gnl_read_until_nl";

	for (int i = 0; i < ARRAY_LEN(files); i++)
		count += test_file(files[i], calls);
	print_test(func, count, total);
	return (0);
}
