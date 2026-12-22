#include "../tests.h"

int	main(void)
{
	char	*str1;
	char	*hello = "Hello";
	char	*str2 = " World";
	char	*exp = "Hello World";
	char	*res;
	int		count = 0;
	int		total = 3;
	char	*func = "gnl_join";

	str1 = strdup(hello);
	if (!str1)
		return (0);
	res = gnl_join(str1, str2);
	if (!res)
		return (0);
	if (strcmp(exp, res) == 0)
		count++;
	else
		print_details(func, str1, exp, res, 1);
	free(res);

	//testcase 2
	res = gnl_join(NULL, str2);
	if (!res)
		return (0);
	if (strcmp(str2, res) == 0)
		count++;
	else
		print_details(func, "NULL and  World", str2, res, 2);
	free(res);

	res = gnl_join(NULL, NULL);
	if (!res)
		return (0);
	if (strcmp("\0", res) == 0)
		count++;
	else
		print_details(func, "NULL", "empty string", res, 3);

	print_test(func, count, total);
	return (3);
}
