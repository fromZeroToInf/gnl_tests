#!/usr/bin/bash

# Optional other line separator, as ASCII code: SEP=9 bash run_tests.sh  (9 = tab)
SEP_FLAG=""
[ -n "$SEP" ] && SEP_FLAG="-D SEP=$SEP"


RED=$'\033[31m'
GREEN=$'\033[32m'
RESET_COLOR=$'\033[0m'

print()
{
	local col=$RED
	[ "$4" = "OK" ] && col="$GREEN"
	printf " %-50s%s%3s / %-3s%s\n" "$1" "$col" "$2" "$3" "$RESET_COLOR"
}

#intro
clear
bash panda.sh
clear

printf "\nForbidden functions check:\n"
rm -f get_next_line.o get_next_line_utils.o
if ! cc -Wall -Wextra -Werror -c ../get_next_line.c ../get_next_line_utils.c; then
	print "Compilation" "-" "-" "FAILED"
else
	INTERNAL_FUNCS=$(grep -E "\);$" ../get_next_line.h | \
		grep -oE "[a-zA-Z_][a-zA-Z0-9_]*\(" | \
		tr -d "(" | \
		paste -sd "|")
	FUNCS=$(nm -u get_next_line.o get_next_line_utils.o | \
		awk '$1 == "U" {print $2}' | sort -u | \
		grep -vxE "$INTERNAL_FUNCS|malloc|free|read")
	COUNT=$(printf "%s" "$FUNCS" | grep -c .)
	if [ "$COUNT" -eq 0 ]; then
		print "Forbidden functions found" "0" "0" "OK"
	else
		print "Forbidden functions found" "$COUNT" "0" "FAILED"
		printf "   %s\n" $FUNCS
	fi
fi
rm -f get_next_line.o get_next_line_utils.o


SIZES="1 2 3 5 10 42 9999 10000000"
FAILED=0

run_bins() {
	local label=$1
	shift
	for bin in $(find bin/public/ -name "test_*"); do
		"$@" "./$bin" || { echo "!! $label reported an error"; FAILED=1; }
	done
}

for bs in $SIZES; do
	echo "===== BUFFER_SIZE=$bs | valgrind ====="
	make fclean 1>/dev/null 2>&1
	make all BUFFER_SIZE=$bs EXTRA_FLAGS="$SEP_FLAG" 1>/dev/null || exit 1
	run_bins valgrind valgrind -q --leak-check=full --show-leak-kinds=all \
		--child-silent-after-fork=yes --error-exitcode=9

	echo "===== BUFFER_SIZE=$bs | ASan ====="
	make fclean 1>/dev/null 2>&1
	make all BUFFER_SIZE=$bs EXTRA_FLAGS="-fsanitize=address $SEP_FLAG" 1>/dev/null || exit 1
	run_bins ASan
done

make fclean 1>/dev/null 2>&1
if [ $FAILED -eq 0 ]; then
	echo "All runs finished without memory errors."
else
	echo "At least one run reported memory errors (see above)."
fi

printf "\nDo you want more mandatory tests from Tripouille?"
read -rp "[y/n] " answer
if [ "$answer" = "y" ]; then
	if [ ! -d "../tripouille/" ]; then
		git clone https://github.com/Tripouille/gnlTester.git ../tripouille
	fi
	make -C "../tripouille/" m
	grep -qx "tripouille" ../.gitignore || echo "tripouille" >> "../.gitignore"
fi

printf "\nDo you want to run bonus tests from shur?"
read -rp "[y/n] " answer
if [ "$answer" = "y" ]; then
	bash run_bonus_tests.sh
fi
printf "\nDo you want to run bonus tests from tripouille?"
read -rp "[y/n] " answer
if [ "$answer" = "y" ]; then
	make -C "../tripouille/" b
else
	clear
	bash anim.sh
	clear
fi

make fclean 1>/dev/null 2>&1
