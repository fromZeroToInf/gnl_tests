#!/usr/bin/bash

SEP_FLAG=""
[ -n "$SEP" ] && SEP_FLAG="-D SEP=$SEP"

for bs in 1 2 3 5 10 42 9999 10000000; do
	echo "===== BUFFER_SIZE=$bs ====="
	make fclean 1>/dev/null 2>&1
	if [ "$ASAN" = "1" ]; then
		make bonus BUFFER_SIZE=$bs EXTRA_FLAGS="-fsanitize=address $SEP_FLAG" 1>/dev/null || exit 1
	else
		make bonus BUFFER_SIZE=$bs EXTRA_FLAGS="$SEP_FLAG" 1>/dev/null || exit 1
	fi
	for bin in $(find bin/bonus/ -name "test_*"); do
		if [ "$VALGRIND" = "1" ]; then
			valgrind -q --leak-check=full --show-leak-kinds=all \
				--child-silent-after-fork=yes --error-exitcode=9 "./$bin" \
				|| echo "!! valgrind hat Fehler gefunden"
		else
			"./$bin"
		fi
	done
done

make fclean 1>/dev/null 2>&1
