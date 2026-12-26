#!/bin/sh
# Prints the path of the z180 library of the compiler.
# usage: sdcclib.sh sdcc

"$1" -mz180 --print-search-dirs | grep / | while read -r dir; do
	for lib in "$dir/z180.lib" "$dir/z180/z180.lib"; do
		if [ -f "$lib" ]; then
			realpath "$lib"
			exit 0
		fi
	done
done | grep . && exit 0

echo "z180.lib not found, is sdcc complete?" >&2
exit 1
