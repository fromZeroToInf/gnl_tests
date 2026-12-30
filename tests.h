# ifndef TESTS_H
# define TESTS_H
# include "../get_next_line.h"
# include <stdio.h>
# include <string.h>
# include <fcntl.h>
# define GREEN "\033[32m"
# define RED "\033[31m"
# define RESET "\033[0m"
# define WIDTH "50"

# ifndef SEP
#  define SEP '\n'
# endif
# define ARRAY_LEN(arr) ((int)(sizeof(arr) / sizeof((arr)[0])))

void	print_details(const char *funcname, const char *input, const char *exp, const char *res, int testcase);
void	print_test(const char *funcname, int correct, int total);

#endif
