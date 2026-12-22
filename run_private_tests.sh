#!/usr/bin/bash

make private || exit 1
BINS=$(find bin/private/ -name "test_[a-zA-Z0-9]*")

for bin in $BINS
do
	"./$bin"
done

make fclean 1>/dev/null 2>&1
