#include "../tests.h"

/*
** Variante a: get_next_line muss bei JEDEM BUFFER_SIZE dieselben Zeilen liefern.
** Jede Erwartungsliste endet mit NULL (nichts mehr zu lesen).
** Liegt in public/, weil get_next_line noch nicht implementiert ist:
** so bricht "make private" nicht beim Linken ab.
*/

static int	test_file(char *path, char **exp, int len, int *total)
{
	int		fd;
	char	*line;
	int		count = 0;
	char	*func = "get_next_line";

	*total += len;
	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		perror(path);
		return (0);
	}
	for (int i = 0; i < len; i++)
	{
		line = get_next_line(fd);
		if (!line && !exp[i])
			count++;
		else if (!line || !exp[i])
			print_details(func, path, exp[i] ? exp[i] : "NULL",
				line ? line : "NULL", i);
		else if (strcmp(exp[i], line) == 0)
			count++;
		else
			print_details(func, path, exp[i], line, i);
		free(line);
	}
	close(fd);
	return (count);
}

int	main(void)
{
	char	*exp_1[] = {
		"ab\n",
		"cd\n",
		"ef\n",
		NULL};
	char	*exp_2[] = {
		"abcdefgh\n",
		"xy\n",
		NULL};
	char	*exp_3[] = {
		NULL};
	char	*exp_4[] = {
		"abc\n",
		NULL};
	char	*exp_5[] = {
		"Lorem ipsum dolor sit amet, consetetur sadipscing elitr,\n",
		"sed diam nonumy eirmod tempor invidunt ut labore et dolore\n",
		"magna aliquyam erat, sed diam voluptua. At vero eos et\n",
		"accusam et justo duo dolores et ea rebum. Stet clita kasd\n",
		"gubergren, no sea takimata sanctus est Lorem ipsum dolor\n",
		"sit amet. Lorem ipsum dolor sit amet, consetetur\n",
		"sadipscing elitr, sed diam nonumy eirmod tempor invidunt\n",
		"ut labore et dolore magna aliquyam erat, sed diam\n",
		"voluptua. At vero eos et accusam et justo duo dolores et\n",
		"ea rebum. Stet clita kasd gubergren, no sea takimata\n",
		"sanctus est Lorem ipsum dolor sit amet.\n",
		NULL};
	int		count = 0;
	int		total = 0;

	count += test_file("test_files/test_1.txt", exp_1, ARRAY_LEN(exp_1), &total);
	count += test_file("test_files/test_2.txt", exp_2, ARRAY_LEN(exp_2), &total);
	count += test_file("test_files/test_3.txt", exp_3, ARRAY_LEN(exp_3), &total);
	count += test_file("test_files/test_4.txt", exp_4, ARRAY_LEN(exp_4), &total);
	count += test_file("test_files/test_5.txt", exp_5, ARRAY_LEN(exp_5), &total);
	print_test("get_next_line", count, total);
	return (0);
}
