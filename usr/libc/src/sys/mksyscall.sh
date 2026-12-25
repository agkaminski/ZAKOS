#!/bin/sh
# Prints the assembler module of one system call.
# usage: mksyscall.sh syscalls.tbl sys_<name>
set -e

name=${2#sys_}
num=$(awk -v name="$name" '$1 == name { print $2 }' "$1")
[ -n "$num" ] || { echo "$name is not in $1" >&2; exit 1; }

echo "; generated from syscalls.tbl, do not edit"
echo ".module sys_$name"
echo ".area _CODE"
echo "___sys_$name::"
if [ "$num" = "-" ]; then
	# -ENOSYS as int (hl) and as long (dehl)
	echo "	ld hl, #-24"
	echo "	ld de, #-1"
	echo "	ret"
else
	# rst pushes its own return address, the kernel drops it and returns
	# straight to our caller
	echo "	ld a, #$num"
	echo "	rst 0x38"
fi
