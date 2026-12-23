#!/usr/bin/bash

SIZES="1 2 3 5 10 42 9999 10000000"
FAILED=0

run_bins() {
	local label=$1
	shift
	for bin in $(find bin/bonus/ -name "test_*"); do
		"$@" "./$bin" || { echo "!! $label reported an error"; FAILED=1; }
	done
}

for bs in $SIZES; do
	echo "===== BUFFER_SIZE=$bs | valgrind ====="
	make fclean 1>/dev/null 2>&1
	make bonus BUFFER_SIZE=$bs 1>/dev/null || exit 1
	run_bins valgrind valgrind -q --leak-check=full --show-leak-kinds=all \
		--child-silent-after-fork=yes --error-exitcode=9

	echo "===== BUFFER_SIZE=$bs | ASan ====="
	make fclean 1>/dev/null 2>&1
	make bonus BUFFER_SIZE=$bs EXTRA_FLAGS="-fsanitize=address" 1>/dev/null || exit 1
	run_bins ASan
done

make fclean 1>/dev/null 2>&1
if [ $FAILED -eq 0 ]; then
	echo "All runs finished without memory errors."
else
	echo "At least one run reported memory errors (see above)."
fi
