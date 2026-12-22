#include "tests.h"

void	print_details(const char *funcname, const char *input, const char *exp, const char *res, int testcase)
{
	printf("%sError on %s\ntest case %d\ninput:%s\nexpected:%s\nresult:%s%s\n\n",
		RED, funcname, testcase, input, exp, res, RESET);
}

void	print_test(const char *funcname, int correct, int total)
{
	const char	*color = RED;

	if (correct == total)
		color = GREEN;
	printf("%s%-40s %3d / %-3d%s\n", color, funcname, correct, total, RESET);
}
