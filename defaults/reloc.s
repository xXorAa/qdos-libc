;
;   r e l o c _ a s m
;
;   Dummy file that is pulled in to set the label
;   for the start of the RELOC area.
;
;   AS68's SROFF mode preserves the custom RELOC section.
;
;   AMENDMENT HISTORY
;   ~~~~~~~~~~~~~~~~~
;   25 Sep 99   DJW   - First version

    .sect RELOC

    .globl    RELOC_START

RELOC_START:

    .end
