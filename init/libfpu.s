;   This is a dummy file to insert at the start of a library to
;   get a comment into it.   It also means that examination of the
;   binary program can tell what versions of the libraries were used.
;
;   It is assembled with AS68. The exported version string identifies the
;   library used by the program.
;
;   AMENDMENT HISTORY
;   ~~~~~~~~~~~~~~~~~
;   10 Mar 96   DJW   - First version
;

    .text

    ; C68 libfpu_a v4.20d

    .globl    LIBFPU_VER
LIBFPU_VER:
    .ascii "C68 libfpu_a v4.20d"
    .dc.b 0

    .end
