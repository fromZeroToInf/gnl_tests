#!/usr/bin/bash

make private || exit 1
BINS=$(find bin/private/ -name "test_[a-zA-Z0-9]*")

for bin in $BINS; do
	"./$bin"
done

for bs in 1 2 3 5 10 9999 10000000; do
    echo "===== BUFFER_SIZE=$bs ====="
    make fclean 1>/dev/null 2>&1
    make private BUFFER_SIZE=$bs 1>/dev/null || exit 1
        "./bin/private/test_gnl_read_until_nl"
done

make fclean 1>/dev/null 2>&1
