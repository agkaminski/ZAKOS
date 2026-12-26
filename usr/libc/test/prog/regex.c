#include <regex.h>
#include <stdio.h>
#include "check.h"
static char b[100];
static void re(int line, const char *pat, int fl, const char *str, int so, int eo, int so1, int eo1)
{
	static regex_t rx; static regmatch_t m[3]; int e = regcomp(&rx, pat, fl);
	if (e) { check_num(line, pat, -e, so); return; }
	e = regexec(&rx, str, 3, m, 0);
	if (e) check_num(line, pat, -1, so);
	else { check_num(line, pat, m[0].rm_so, so); check_num(line, "end", m[0].rm_eo, eo); check_num(line, "1", m[1].rm_so, so1); check_num(line, "1 end", m[1].rm_eo, eo1); }
	regfree(&rx);
}
#define RE(...) re(__LINE__, __VA_ARGS__)
int main(void)
{
	RE("b+", REG_EXTENDED, "abbbc", 1, 4, -1, -1); RE("(a|bc)d", REG_EXTENDED, "xbcd", 1, 4, 1, 3); RE("^[0-9]{2,3}$", REG_EXTENDED, "1234", -1, 0, 0, 0);
	RE("^[0-9]{2,3}$", REG_EXTENDED, "123", 0, 3, -1, -1); RE("[[:alpha:]]*x", REG_EXTENDED, "12abx", 2, 5, -1, -1); RE("\\(ab*\\)\\1", 0, "xabbabb", 1, 7, 1, 4);
	RE("HeL", REG_ICASE, "say hello", 4, 7, -1, -1); RE("a(b?c)*d", REG_EXTENDED, "zabccbcd", 1, 8, 5, 7); RE("(", REG_EXTENDED, "", -REG_EPAREN, 0, 0, 0); RE("[^a-c]$", 0, "abcd", 3, 4, -1, -1);
	RE("(foo|bar|(baz)+)end", REG_EXTENDED, "xx barbazbazend", 6, 15, 6, 12);
	{ regex_t rx; NUM(regcomp(&rx, "[a", 0), REG_EBRACK); regerror(REG_EBRACK, &rx, b, sizeof b); STR(b, "brackets ([ ]) not balanced"); }
	DONE();
}
