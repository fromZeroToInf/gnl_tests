#!/usr/bin/bash

# Optional other line separator, as ASCII code: SEP=9 bash run_bonus_tests.sh  (9 = tab)
SEP_FLAG=""
[ -n "$SEP" ] && SEP_FLAG="-D SEP=$SEP"


# Bonus-Tests mit verschiedenen BUFFER_SIZE-Werten.
# Optional:
#   VALGRIND=1 bash run_bonus_tests.sh  -> zusaetzlich Leck-Pruefung mit valgrind
#   ASAN=1 bash run_bonus_tests.sh      -> AddressSanitizer: erkennt Zugriffe
#                                          hinter das Array rest[FD_MAX]
#                                          (valgrind sieht die nicht)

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
