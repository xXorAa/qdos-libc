/*							   _ v f s c a n f							   */

/* This funcion forms the basis for all the scanf family of functions.
 * The function returns EOF on end of input, and a short count for
 * missing or illegal data items. Hooks are provided for the floating
 * point input routines.
 */

#include <ctype.h>
#include "stdiolib.h"
#include "bitset.h"

#define CHARSET 	(1 << CHAR_BIT)

#define BLANK(c)	isspace(c)	/* was ((c) == ' ' || (c) == '\t') */
#define NEXTCH()	(nbytes++, ch = getc(fp))
#define ENDFIELD() \
  if (fieldok) { \
        matched++; \
	if (! noassign) items++; \
  } \
  else \
	goto Putback;

/* Conversion of each digit to the internal number representation
 * relies on the fact that the character codes for '0-'9', the
 * codes for 'a'-'f' and the codes for 'A'-'F' are each ordered
 * consecutively.
 */

#if '0'+1 != '1' || '1'+1 != '2' || '2'+1 != '3' || '3'+1 != '4' || \
	'4'+1 != '5' || '5'+1 != '6' || '6'+1 != '7' || '7'+1 != '8' || \
	'8'+1 != '9' || \
	'a'+1 != 'b' || 'b'+1 != 'c' || 'c'+1 != 'd' || 'd'+1 != 'e' || \
	'e'+1 != 'f' || \
	'A'+1 != 'B' || 'B'+1 != 'C' || 'C'+1 != 'D' || 'D'+1 != 'E' || \
	'E'+1 != 'F'
  << Violation of collating sequence assumption >>
#endif

int __vfscanf F3(register FILE *, fp, register CONST char *, fmt, VA_LIST, args)

{
  int items;			/* number of items done */
  int matched;			/* completed conversions, including suppressed */
  int ch;			/* next character */
  int lch;			/* lowercase version of character */
  int i;			/* general index */
  int nbytes;			/* bytes read */
  char *p;			/* string pointer */
  char skipspace;		/* force white space skip */
  char noassign;		/* do not do assignment */
  char longdoubleflag;		/* pointer is longdouble */
  char longflag;		/* pointer is long */
  char longlongflag;		/* pointer is long long */
  char shortflag;		/* pointer is short */
  char charflag;		/* pointer is signed/unsigned char */
  char fieldok; 		/* this field parsed ok */
  char invertedset; 	/* inverted set */
  char sign;			/* conversion is signed */
  char negative;		/* number is negative */
  int fieldwidth;		/* width of field */
  unsigned radix;		/* radix for conversion */
  unsigned lastdigit;		/* last digit (0-9) in radix */
  long longv;			/* long value for conversion */
  unsigned long long ullvalue;	/* C99 long long value */
  bitstring(cset, CHARSET); /* set for %[] */

/* Prime the look ahead character */
  if (*fmt == 0)
        return 0;
  ch = getc(fp);

  for (nbytes = items = matched = 0; ; fmt++) {

/* Skip whitespace in format */
#ifdef GENERIC
	for (skipspace = 0; BLANK(*fmt); fmt++)
#else
	for (skipspace = 0; BLANK((unsigned char)*fmt); fmt++)
#endif
	  skipspace = 1;

/* Check for end of format or end of input */
        if (*fmt == 0) {
          (void) ungetc(ch, fp);
          return items;
        }
        if (ch == EOF && *fmt != '%')
          goto Putback;

/* Check for verbatim character */
	if (*fmt != '%') {
          if (skipspace)
            while (BLANK(ch))
              NEXTCH();

	  if (ch != *fmt)
		goto Putback;

	  NEXTCH();
	  continue;
	}

#ifdef GENERIC
/* Format precursor seen --- see if assignment required */
	if ((noassign = *++fmt == '*') != 0)
	  fmt++;
#else
	/*	Check for %% sequence */
	if (*++fmt == '%') {

	  if (ch != *fmt)
		goto Putback;

	  NEXTCH();
	  continue;
	}
/* Format precursor seen --- see if assignment required */
	if ((noassign = *fmt == '*') != 0)
	  fmt++;
#endif /* GENERIC */

/* Check for width specification */
	fieldwidth = -1;
	if (*fmt >= '0' && *fmt <= '9') {
	  for (fieldwidth = 0; *fmt >= '0' && *fmt <= '9'; )
		fieldwidth = fieldwidth * 10 + *fmt++ - '0';
	}

/* Check for C99 length modifiers. */
	longflag = shortflag = longlongflag = charflag = longdoubleflag = 0;
	if (*fmt == 'h') {
	  shortflag = 1;
	  ++fmt;
	  if (*fmt == 'h') {
		shortflag = 0;
		charflag = 1;
		++fmt;
	  }
	} else if (*fmt == 'l') {
	  longflag = 1;
	  ++fmt;
	  if (*fmt == 'l') {
		longflag = 0;
		longlongflag = 1;
		++fmt;
	  }
	} else if (*fmt == 'j') {
	  longlongflag = 1;
	  ++fmt;
	} else if (*fmt == 'z' || *fmt == 't') {
	  longflag = 1;
	  ++fmt;
	} else if (*fmt == 'L') {
	  longdoubleflag = 1;
	  ++fmt;
	}

/* Skip whitespace in the input stream */
        if (skipspace || (*fmt != 'c' && *fmt != '[' && *fmt != 'n')) {
	  while (isspace(ch))
		NEXTCH();
	}

/* Assume that field is not parsed */
	fieldok = 0;

/* Initialise number conversion --- assume unsigned decimal */
	longv	  = 0;
	ullvalue  = 0;
	negative  = 0;
	sign	  = 0;
	radix	  = 10;
	lastdigit = '9';

	switch (*fmt) {

/* Bytes read */
	case 'n':
          if (!noassign) {
            if (shortflag)
              *VA_ARG(args, short *) = (short) nbytes;
            else if (charflag)
              *VA_ARG(args, signed char *) = (signed char) nbytes;
            else if (longlongflag)
              *VA_ARG(args, long long *) = (long long) nbytes;
            else if (longflag)
              *VA_ARG(args, long *) = (long) nbytes;
            else
              *VA_ARG(args, int *) = nbytes;
          }
          matched++;
	  break;

/* Pointer */
	case 'p':
	  longflag	= sizeof(void *) > sizeof(unsigned int);
	  longlongflag = 0;
	  radix 	= 16;
	  goto oxud;

/* General integer */
	case 'i': radix = 0; sign = 1; goto oxud;
	case 'd': sign = 1; goto oxud;
	case 'o': radix = 8; lastdigit = '7'; goto oxud;
	case 'x': radix = 16; goto oxud;
	case 'u':

oxud:
/* All integer conversions permit an optional sign. */
          if (fieldwidth != 0 && (ch == '+' || ch == '-')) {
            negative = (ch == '-');
            NEXTCH();
            if (fieldwidth > 0)
              fieldwidth--;
          }

/* %i selects decimal, octal or hexadecimal from the prefix.  The
 * initial zero is a valid digit even if no more input follows. */
          if (radix == 0) {
            radix = 10;
            if (fieldwidth != 0 && ch == '0') {
              fieldok = 1;
              NEXTCH();
              if (fieldwidth > 0)
                fieldwidth--;
              radix = 8;
              lastdigit = '7';
              if (fieldwidth != 0 && (ch == 'x' || ch == 'X')) {
                radix = 16;
                lastdigit = '9';
                fieldok = 0;
                NEXTCH();
                if (fieldwidth > 0)
                  fieldwidth--;
              }
            }
          }
/* %x also accepts the optional 0x prefix. */
          else if (radix == 16 && fieldwidth != 0 && ch == '0') {
            fieldok = 1;
            NEXTCH();
            if (fieldwidth > 0)
              fieldwidth--;
            if (fieldwidth != 0 && (ch == 'x' || ch == 'X')) {
              fieldok = 0;
              NEXTCH();
              if (fieldwidth > 0)
                fieldwidth--;
            }
          }


/* Scan and convert */
	  while (fieldwidth < 0 || fieldwidth--) {
	if (ch >= '0' && ch <= lastdigit)
	  ch -= '0';
	else if (ch == EOF)
	  break;
	else {
	  lch = TOLOWER(ch);
	  if (lch >= 'a' && (lch += 10 - 'a') < radix)
		ch = lch;
	  else
		break;
	}
	if (longlongflag)
	  ullvalue = ullvalue * radix + ch;
	else
	  longv = longv * radix + ch;
	NEXTCH();
	fieldok = 1;
	  }

/* Complete the conversion */	   
	  if (! noassign) {
	if (longlongflag) {
	  if (negative)
		ullvalue = 0ULL - ullvalue;
	  if (sign)
		*VA_ARG(args, long long *) = (long long)ullvalue;
	  else
		*VA_ARG(args, unsigned long long *) = ullvalue;
	} else if (negative)
	  longv = -longv;
	if (!longlongflag && longflag)
	  if (sign) *VA_ARG(args, long *)			= longv;
	  else		*VA_ARG(args, unsigned long *)	= longv;
	else if (!longlongflag && shortflag)
	  if (sign) *VA_ARG(args, short *)			= (short) longv;
	  else		*VA_ARG(args, unsigned short *) = (unsigned short) longv;
	else if (!longlongflag && charflag)
	  if (sign) *VA_ARG(args, signed char *) = (signed char)longv;
	  else     *VA_ARG(args, unsigned char *) = (unsigned char)longv;
	else if (!longlongflag)
	  if (sign) *VA_ARG(args, int *)			= (int) longv;
	  else		*VA_ARG(args, unsigned int *)	= (unsigned int) longv;
	  }
	  ENDFIELD();
	  break;

/* Floating point */
	case 'e':
	case 'f':
	case 'g':
	  (void) ungetc(ch, fp);
	  if (noassign)
	i	= 0;
	  else {
	if (longdoubleflag)
	  i   = 1;
	else if (longflag)
	  i   = 2;
	else
	  i   = 3;
	  }
	  nbytes += __tvc(fp, fieldwidth, &args, i, &fieldok);
	  ch = getc(fp);
	  ENDFIELD();
	  break;

/* Single character */
	case 'c':
	  if (fieldwidth == -1)
	fieldwidth = 1;

/* Initialise the string pointer */ 
	  if (! noassign)
		p = VA_ARG(args, char *);
	
	  while (fieldwidth-- && ch >= 0) {
	if (! noassign)
	  *p++ = ch;
	NEXTCH();
	fieldok = 1;
	  }
	  ENDFIELD();
	  break;

	case 's':

/* Initialise the string pointer */    
	  if (! noassign)
	p = VA_ARG(args, char *);
	
	  while (fieldwidth < 0 || fieldwidth--) {
		if (ch <= 0 || BLANK(ch))
	  break;
	if (! noassign)
	  *p++ = ch;
	NEXTCH();
	fieldok = 1;
	  }

/* Terminate the string with a null */
	  if (fieldok && ! noassign)
	*p++ = 0;
	  ENDFIELD();
	  break;

	case '[':

 /* Clear the bit set */
	  bitempty(cset, CHARSET);

/* Check for inverted set */
	  if ((invertedset = *++fmt == '^') != 0)
	fmt++;

/* Check for right bracket in set */
	  if (*fmt == ']')
		bitset(cset, *fmt++);

/* Scan search set, setting bits */
	  while (*fmt != 0 && *fmt != ']') {
	if (fmt[1] != '-' || fmt[2] == ']' || fmt[2] == 0 || fmt[0] > fmt[2])
	  bitset(cset, *fmt++);
	else {
	  for (i = fmt[0]; i <= fmt[2]; i++)
		bitset(cset, i);
	  fmt += 3;
	}
	  }

/* Check for unsatisfactory set construction */
	  if (*fmt != ']')
	goto Putback;

/* Initialise string pointer */
	  if (! noassign)
	p = VA_ARG(args, char *);

/* Scan input for satisfactory characters */
	  while (fieldwidth < 0 || fieldwidth--) {
#ifdef GENERIC
		if (BLANK(ch) || ch <= 0 || ! (bittest(cset, ch) ^ invertedset))
#else
		if (ch <= 0 || ! ((bittest(cset, ch) != 0) ^ invertedset))
#endif
	  break;
	if (! noassign)
	  *p++ = ch;
	NEXTCH();
	fieldok = 1;
	  }

/* Terminate string with null */
	  if (fieldok && ! noassign)
	*p++ = 0;
	  ENDFIELD();
	  break;
	}
  }

/* Restore the look ahead character */
Putback:
  (void) ungetc(ch, fp);
  if (ch == EOF && items == 0 && matched == 0)
    return EOF;
  return items;














}
