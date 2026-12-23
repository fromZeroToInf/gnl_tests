#include "../tests.h"
#include "../../get_next_line_bonus.h"
#include <sys/wait.h>

/*
** Bonus tests: several fds at the same time.
** The expected lines are generated from the test files themselves
** (read the file, cut at every \n) -> independent of BUFFER_SIZE.
*/

typedef struct s_src
{
	int		fd;
	char	*name;
	char	*content;
	int		pos;
	int		done;
}	t_src;

static char	*read_file(char *path)
{
	static char	buf[8][8192];
	static int	slot = 0;
	char		*content;
	int			fd;
	int			len;

	content = buf[slot++ % 8];
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (NULL);
	len = read(fd, content, 8191);
	close(fd);
	if (len < 0)
		return (NULL);
	content[len] = '\0';
	return (content);
}

/* next expected line (including \n) or NULL at the end */
static char	*next_expected(t_src *s)
{
	char	*start = s->content + s->pos;
	char	*nl;
	int		len;

	if (*start == '\0')
		return (NULL);
	nl = strchr(start, '\n');
	if (nl)
		len = nl - start + 1;
	else
		len = strlen(start);
	s->pos += len;
	return (strndup(start, len));
}

static int	open_src(t_src *s, char *path)
{
	s->name = path;
	s->content = read_file(path);
	s->fd = open(path, O_RDONLY);
	s->pos = 0;
	s->done = 0;
	if (!s->content || s->fd < 0)
	{
		perror(path);
		return (0);
	}
	return (1);
}

/* check one call for s; returns 1 on success */
static int	check_one(t_src *s, char *func, int testcase)
{
	char	*exp = next_expected(s);
	char	*line = get_next_line(s->fd);
	int		ok;

	if (!exp && !line)
		ok = 1;
	else if (!exp || !line)
		ok = 0;
	else
		ok = (strcmp(exp, line) == 0);
	if (!ok)
		print_details(func, s->name, exp ? exp : "NULL",
			line ? line : "NULL", testcase);
	if (!exp)
		s->done = 1;
	free(exp);
	free(line);
	return (ok);
}

/* 1) Round robin: 3, 4, 5, 3, 4, 5, ... until all are done */
static void	test_round_robin(void)
{
	char	*func = "bonus: round robin (3 files)";
	t_src	s[3];
	int		count = 0;
	int		total = 0;
	int		active = 3;

	if (!open_src(&s[0], "test_files/test_1.txt")
		|| !open_src(&s[1], "test_files/test_2.txt")
		|| !open_src(&s[2], "test_files/test_5.txt"))
		return ;
	while (active > 0)
	{
		active = 0;
		for (int i = 0; i < 3; i++)
		{
			if (s[i].done)
				continue ;
			count += check_one(&s[i], func, total++);
			if (!s[i].done)
				active++;
		}
	}
	for (int i = 0; i < 3; i++)
		close(s[i].fd);
	print_test(func, count, total);
}

/* 2) Uneven: three lines from test_5, then one from test_2, ... */
static void	test_uneven(void)
{
	char	*func = "bonus: uneven";
	t_src	a;
	t_src	b;
	int		count = 0;
	int		total = 0;

	if (!open_src(&a, "test_files/test_5.txt")
		|| !open_src(&b, "test_files/test_2.txt"))
		return ;
	while (!a.done || !b.done)
	{
		for (int i = 0; i < 3 && !a.done; i++)
			count += check_one(&a, func, total++);
		if (!b.done)
			count += check_one(&b, func, total++);
	}
	close(a.fd);
	close(b.fd);
	print_test(func, count, total);
}

/*
** 3) Close one fd in the middle, the other one keeps going.
** Note: after close(), rest[fd] may still hold text that was already read
** (depending on BUFFER_SIZE). get_next_line keeps returning it until it
** calls read() again and gets the error. That is normal for this design
** and is not graded here. The test still calls get_next_line on the
** closed fd until NULL so that rest[fd] gets freed: otherwise a fd opened
** later with the same number would get old data (and valgrind reports a leak).
*/
static void	test_close_middle(void)
{
	char	*func = "bonus: close fd in the middle";
	t_src	a;
	t_src	b;
	char	*line;
	int		count = 0;
	int		total = 0;
	int		guard = 0;

	if (!open_src(&a, "test_files/test_1.txt")
		|| !open_src(&b, "test_files/test_5.txt"))
		return ;
	count += check_one(&a, func, total++);
	count += check_one(&b, func, total++);
	close(a.fd);
	line = get_next_line(a.fd);
	while (line && guard++ < 100)
	{
		free(line);
		line = get_next_line(a.fd);
	}
	total++;
	if (!line)
		count++;
	else
		print_details(func, "closed fd", "NULL eventually", line,
			total - 1);
	free(line);
	while (!b.done)
		count += check_one(&b, func, total++);
	close(b.fd);
	print_test(func, count, total);
}

/* 4) stdin (fd 0) mixed with a file. fd 0 is redirected to a file with dup2 */
static void	test_stdin(void)
{
	char	*func = "bonus: stdin + file";
	t_src	in;
	t_src	f;
	int		tmp;
	int		count = 0;
	int		total = 0;

	if (!open_src(&in, "test_files/test_2.txt")
		|| !open_src(&f, "test_files/test_1.txt"))
		return ;
	tmp = in.fd;
	if (dup2(tmp, 0) < 0)
	{
		perror("dup2");
		return ;
	}
	close(tmp);
	in.fd = 0;
	in.name = "stdin (test_2.txt)";
	while (!in.done || !f.done)
	{
		if (!in.done)
			count += check_one(&in, func, total++);
		if (!f.done)
			count += check_one(&f, func, total++);
	}
	close(f.fd);
	print_test(func, count, total);
}

/* 5) Pipe as source, mixed with a file */
static void	test_pipe(void)
{
	char	*func = "bonus: pipe + file";
	char	*data = "foo\nbar\n\nlast";
	t_src	p;
	t_src	f;
	int		fds[2];
	int		count = 0;
	int		total = 0;

	if (pipe(fds) < 0 || !open_src(&f, "test_files/test_1.txt"))
		return ;
	write(fds[1], data, strlen(data));
	close(fds[1]);
	p.fd = fds[0];
	p.name = "pipe";
	p.content = data;
	p.pos = 0;
	p.done = 0;
	while (!p.done || !f.done)
	{
		if (!p.done)
			count += check_one(&p, func, total++);
		if (!f.done)
			count += check_one(&f, func, total++);
	}
	close(p.fd);
	close(f.fd);
	print_test(func, count, total);
}

/* 6) High fd: FD_MAX - 1 must work */
static void	test_high_fd(void)
{
	char	*func = "bonus: fd = FD_MAX - 1";
	t_src	s;
	int		high;
	int		count = 0;
	int		total = 0;

	if (!open_src(&s, "test_files/test_1.txt"))
		return ;
	high = dup2(s.fd, FD_MAX - 1);
	close(s.fd);
	if (high < 0)
	{
		printf("%-40s skipped (dup2 to %d not possible, ulimit -n?)\n",
			func, FD_MAX - 1);
		return ;
	}
	s.fd = high;
	while (!s.done)
		count += check_one(&s, func, total++);
	close(high);
	print_test(func, count, total);
}

/*
** 7) Invalid fds: must return NULL and must not crash.
** Every case runs in its own child process (fork), so that a crash
** (e.g. access past the end of the array) is detected and reported
** instead of ending the whole test.
*/
static int	safe_call(int fd)
{
	pid_t	pid;
	int		status;
	char	*line;

	fflush(stdout);
	pid = fork();
	if (pid == 0)
	{
		line = get_next_line(fd);
		_exit(line == NULL ? 0 : 1);
	}
	waitpid(pid, &status, 0);
	if (WIFSIGNALED(status))
		return (2);
	return (WEXITSTATUS(status));
}

static void	test_invalid_fds(void)
{
	char	*func = "bonus: invalid fds";
	int		fds[] = {-1, 42, FD_MAX, FD_MAX + 1, FD_MAX + 100000};
	char	*names[] = {"-1", "42 (not open)", "FD_MAX",
		"FD_MAX + 1", "FD_MAX + 100000"};
	char	*res[] = {"NULL", "not NULL", "crash"};
	int		count = 0;
	int		total = ARRAY_LEN(fds);
	int		r;

	for (int i = 0; i < ARRAY_LEN(fds); i++)
	{
		r = safe_call(fds[i]);
		if (r == 0)
			count++;
		else
			print_details(func, names[i], "NULL", res[r], i);
	}
	print_test(func, count, total);
}

int	main(void)
{
	test_round_robin();
	test_uneven();
	test_close_middle();
	test_pipe();
	test_high_fd();
	test_invalid_fds();
	test_stdin();
	return (0);
}
