# Looks for wrong code of sdcc 4.6.0 in its .asm output.
#
#	0x7FFFFFuL >> n
#
# (a 32-bit constant with a zero byte, shifted by a variable) puts n + 1 in A,
# then stores the constant in memory, using A for the zero byte. The shift is
# done 0 times. Whether it happens depends on the allocation of registers.
#
# To work around it put the constant in a volatile variable, or use a constant
# without zero bytes.

/^;/ { next }
/^_[A-Za-z0-9_]+::?$/ { name = $1; sub(/^_/, "", name); sub(/:+$/, "", name) }
state == 2 && $1 == "jr" && $2 ~ /^[0-9]+\$$/ {
	print FILENAME ": error: sdcc generated a wrong shift in " name "(), see check.awk" > "/dev/stderr"
	bad = 1
}
{
	if ($0 ~ /^\txor\ta, a$/) state = 1
	else if (state == 1 && $0 ~ /^\tld\t.*, a$/) state = 1
	else if (state == 1 && $0 ~ /^\tinc\ta$/) state = 2
	else state = 0
}
END { exit bad }
