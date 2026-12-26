/*
 * localeconv - set components of a struct according to current locale
 */

#include <limits.h>
#include <locale.h>

extern struct lconv _lc;

struct lconv *
localeconv(void)
{
	struct lconv *lcp = &_lc;

	lcp->decimal_point = (char *) ".";
	lcp->thousands_sep = (char *) "";
	lcp->grouping = (char *) "";
	lcp->int_curr_symbol = (char *) "";
	lcp->currency_symbol = (char *) "";
	lcp->mon_decimal_point = (char *) "";
	lcp->mon_thousands_sep = (char *) "";
	lcp->mon_grouping = (char *) "";
	lcp->positive_sign = (char *) "";
	lcp->negative_sign = (char *) "";
	lcp->int_frac_digits = CHAR_MAX;
	lcp->frac_digits = CHAR_MAX;
	lcp->p_cs_precedes = CHAR_MAX;
	lcp->p_sep_by_space = CHAR_MAX;
	lcp->n_cs_precedes = CHAR_MAX;
	lcp->n_sep_by_space = CHAR_MAX;
	lcp->p_sign_posn = CHAR_MAX;
	lcp->n_sign_posn = CHAR_MAX;

	return lcp;
}
