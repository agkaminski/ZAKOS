/* The <assert.h> header contains a macro called "assert" that allows
 * programmers to put assertions in the code.  These assertions can be verified
 * at run time.  If an assertion fails, an error message is printed and the
 * program aborts.  Define NDEBUG before including this header to disable them.
 */

#undef assert

#ifdef NDEBUG
#define assert(expr)	((void) 0)
#else
#define	__str(x)	# x
#define	__xstr(x)	__str(x)

void __bad_assertion(const char *_mess);
#define	assert(expr)	((expr) ? (void) 0 : \
				__bad_assertion("Assertion \"" #expr \
				    "\" failed, file " __FILE__ \
				    ", line " __xstr(__LINE__) "\n"))
#endif
