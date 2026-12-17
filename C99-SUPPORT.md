# QDOS libc C99 support status

This is a documented **C99 subset**, not a claim that the library conforms to all of ISO C99. The C99-capable compiler already exists in the QDOS toolchain; this work updates the libc and its build/test path.

## Build dialects

- GCC 16.2.0 libc/runtime builds use `-std=gnu99 -fno-builtin -fcommon`.
- The GCC 2.95.3 toolchain remains on its legacy GNU89 path.
- The QDOS ABI used here has 8-bit bytes; 16-bit `short`; 32-bit `int`, `long`, pointers and `size_t`; 64-bit `long long`/`intmax_t`; and a 12-byte extended `long double` representation.

## Implemented subset

### Headers and integer types

The headers now provide C99-oriented `<stdbool.h>`, `<stdint.h>`, and `<inttypes.h>` definitions, including exact/least/fast-width integer types, pointer and maximum-width types, limit/constant macros, and the `PRI*`/`SCN*` format macros. Related `<stddef.h>`, `<stdarg.h>`, `<limits.h>`, `<float.h>`, `<stdio.h>`, `<stdlib.h>`, `<ctype.h>`, and wide-character declarations were updated for the target ABI. Target compile tests cover the integer and floating type assumptions and the `wint_t`/`sig_atomic_t` limits.

### Standard library and character classification

Implemented C99 long-long and maximum-width conversion interfaces include `strtoll`, `strtoull`, `strtoimax`, and `strtoumax`, plus the related `atoll`, `llabs`, `lldiv`, `imaxabs`, and `imaxdiv` interfaces. `<ctype.h>` gains `isblank`.

### Formatted I/O

`snprintf` and `vsnprintf` are added. The integer formatting/scanning paths recognize the C99 integer length modifiers `hh`, `ll`, `j`, `z`, and `t`, including the corresponding `%n` pointer widths. This does not make all C99 floating formats available; see limitations below.

### Math

For GCC C99 builds, `<math.h>` adds `float_t`/`double_t`, `FP_*` classification values, the classification/sign/comparison macros (`fpclassify`, `isfinite`, `isinf`, `isnan`, `isnormal`, `signbit`, and the ordered-comparison macros), plus `INFINITY` and `NAN`, using the target compiler's builtins. Other C99 math functions are not asserted to be present solely because legacy declarations or constants exist in `<math.h>`.

### Wide characters

The library implements wide-string and wide-memory operations, wide-character classification and case mapping, and the basic `mbtowc`, `wctomb`, `mbstowcs`, and `wcstombs` conversions. This is deliberately a single-byte locale model: conversion accepts values representable in one unsigned byte and reports `EILSEQ` for out-of-range values. It is not a multibyte/Unicode locale implementation.

## Known limitations

- This is not full C99 libc conformance. Some declarations in `<wchar.h>` do not yet have implementations.
- Restartable multibyte APIs (`mbrtowc`, `wcrtomb`, `mbsrtowcs`, `wcsrtombs`), wide formatted I/O, wide numeric conversions, and wide time formatting are not implemented.
- `<complex.h>` and `<fenv.h>` are not provided. The compiler's support for a language type does not imply that the corresponding standard library API exists.
- The math additions above are the implemented C99 math subset; many C99 math functions and the floating-environment interface remain unavailable or unverified.
- Floating formatted I/O remains limited to the existing `e`/`E`, `f`, and `g`/`G` paths. `%F` and hexadecimal `%a`/`%A` formats are not implemented. Although the parser recognizes `L`, stdio's internal `longdouble` is configured as `double`; `%Lf` and other long-double formatted I/O are therefore **not supported** for this target's 12-byte `long double` ABI.
- C99 target suites (runtime, wide-character, and math) have now run in sQLux against the rebuilt libc and passed. This targeted runtime check does not imply full ISO C99 conformance.

## Verification workflow and results

Run from this directory, supplying the QDOS compiler that is being tested:

```sh
make -f Makefile.gcc check-c99 CC='qdos-gcc -std=c99 -pedantic-errors -fno-builtin'
make -f Makefile.gcc host-check-c99 HOSTCC=cc
```

`check-c99` syntax-checks the header, stdlib/stdio, wide-character, and math probes with the target compiler. `host-check-c99` executes the wide-runtime, integer-conversion/ctype, and math-classification regressions on the host; these host runs do not prove QDOS runtime behavior.

For a full GCC 2.95.3 library build, use the newer `as68` for both assembly rules; the old assembler rejects the intentional `symbol-*` relative expressions in the sprite tables:

```sh
LEGACY=/path/to/qdos-gcc/2.95.3/bin
CURRENT=/path/to/qdos-gcc/16.2.0/bin
PATH="$LEGACY:$CURRENT:$PATH" make -B -f Makefile.gcc all \
  CC="$LEGACY/qdos-gcc" AS="$LEGACY/qdos-as" \
  AS68="$CURRENT/as68" AS68_SROFF="$CURRENT/as68" \
  AR="$LEGACY/qdos-ar" ARFLAGS=-rc
```

Verified in the current worktree:

- Target C99 syntax checks passed for all four probes.
- Host regression checks passed.
- A forced GCC 16.2.0 full `libc.a` build completed in an isolated scratch copy; the resulting archive contains 701 members. The build emitted six warnings in existing signal/init code (`signal/siginit.c`, `<stdin>` from generated/preprocessed code, and `init/conqpac.c`).
- The individual C99 runtime, wide-runtime, and math probes were linked as QDOS executables and packaged in an earlier QXL/WIN image. For the final guest check, the combined `C99TEST` runner was linked against the rebuilt scratch `./libc.a` with `-nodefaultlibs`, explicit `-lgcc`, and a second `libc.a` pass; verbose output confirmed no default `-lc`, and `file` identified the result as a QDOS executable.
- A forced GCC 2.95.3 build of the `wide`, `stdlib`, `stdio`, and `ctype` subsets completed (142 compiler recipe invocations, no errors). The full GCC 2.95.3 archive build also completed when the GCC 16.2.0 `as68` was explicitly selected for `AS68` and `AS68_SROFF`, while keeping the legacy compiler and `qdos-as`. The old 2.95.3 `as68` rejects the sprite sources' `symbol-*` PC-relative expressions (`arrow.s` lines 35–36); those expressions are intentional and must not be rewritten as symbol-minus-label for references that need external relocations. The rebuilt archive extracted 700 members, including the sprite objects.
- On December 17, 2026, the combined runner was booted from a WIN image in an isolated sQLux MCP session; the screen showed `C99 runtime PASS`, `C99 wide PASS`, and `C99 math PASS`. The first guest run exposed a test bug: `wmemmove` copied 8 elements without the string terminator, while the assertion compared a terminated string. The test now copies 9 elements; the library implementation was unchanged. The registered desktop MCP remained unusable (bad file descriptor), so the isolated direct sQLux process was shut down after capturing the passing screen.
