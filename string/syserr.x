;
; System error messages indexed by the errno values in errno.h.
;
    .text
    .even

error_67:
    .dc.b "Operation now in progress",0
error_66:
    .dc.b "Operation already in progress",0
error_65:
    .dc.b "No route to host",0
error_64:
    .dc.b "Host is down",0
error_63:
    .dc.b "Connection refused",0
error_62:
    .dc.b "Connection timed out",0
error_61:
    .dc.b "Too many references: cannot splice",0
error_60:
    .dc.b "Cannot send after transport endpoint shutdown",0
error_59:
    .dc.b "Transport endpoint is not connected",0
error_58:
    .dc.b "Transport endpoint is already connected",0
error_57:
    .dc.b "No buffer space available",0
error_56:
    .dc.b "Connection reset by peer",0
error_55:
    .dc.b "Software caused connection abort",0
error_54:
    .dc.b "Network dropped connection because of reset",0
error_53:
    .dc.b "Network is unreachable",0
error_52:
    .dc.b "Network is down",0
error_51:
    .dc.b "Cannot assign requested address",0
error_50:
    .dc.b "Address already in use",0
error_49:
    .dc.b "Address family not supported by protocol",0
error_48:
    .dc.b "Protocol family not supported",0
error_47:
    .dc.b "Operation not supported on transport endpoint",0
error_46:
    .dc.b "Socket type not supported",0
error_45:
    .dc.b "Protocol not supported",0
error_44:
    .dc.b "Protocol not available",0
error_43:
    .dc.b "Protocol wrong type for socket",0
error_42:
    .dc.b "Message too long",0
error_41:
    .dc.b "Destination address required",0
error_40:
    .dc.b "Socket operation on non-socket",0
error_39:
    .dc.b "Directory not empty",0
error_38:
    .dc.b "Function not implemented",0
error_37:
    .dc.b "No locks available",0
error_36:
    .dc.b "Filename too long",0
error_35:
    .dc.b "Resource deadlock avoided",0
error_34:
    .dc.b "Math function result is out of range",0
error_33:
    .dc.b "Math function argument error",0
error_32:
    .dc.b "Broken pipe",0
error_31:
    .dc.b "Too many links",0
error_30:
    .dc.b "Read-only file system",0
error_29:
    .dc.b "Seek issued to pipe",0
error_28:
    .dc.b "No space left",0
error_27:
    .dc.b "File is too large",0
error_26:
    .dc.b "Text file is busy",0
error_25:
    .dc.b "Not a terminal",0
error_24:
    .dc.b "No more files (units) allowed for this process",0
error_23:
    .dc.b "No more files (units) allowed",0
error_22:
    .dc.b "Invalid argument",0
error_21:
    .dc.b "Is a directory",0
error_20:
    .dc.b "Not a directory",0
error_19:
    .dc.b "No such device",0
error_18:
    .dc.b "Cross-device link",0
error_17:
    .dc.b "File already exists",0
error_16:
    .dc.b "Resource is busy",0
error_15:
    .dc.b "Bulk device required",0
error_14:
    .dc.b "Bad address",0
error_13:
    .dc.b "Access denied",0
error_12:
    .dc.b "No memory available",0
error_11:
    .dc.b "No more processes allowed",0
error_10:
    .dc.b "No child process",0
error_9:
    .dc.b "Bad file number",0
error_8:
    .dc.b "Exec format error",0
error_7:
    .dc.b "Arg list is too long",0
error_6:
    .dc.b "No such device or address",0
error_5:
    .dc.b "I/O error",0
error_4:
    .dc.b "Interrupted system call",0
error_3:
    .dc.b "No such process",0
error_2:
    .dc.b "No such file or directory",0
error_1:
    .dc.b "User is not owner",0
error_0:
    .dc.b "Unknown error code",0
    .even

    .data
    .even
    .globl _sys_errlist
    .globl _sys_nerr

_sys_errlist:
    .dc.l error_0,error_1,error_2,error_3,error_4,error_5,error_6,error_7
    .dc.l error_8,error_9,error_10,error_11,error_12,error_13,error_14,error_15
    .dc.l error_16,error_17,error_18,error_19,error_20,error_21,error_22,error_23
    .dc.l error_24,error_25,error_26,error_27,error_28,error_29,error_30,error_31
    .dc.l error_32,error_33,error_34,error_35,error_36,error_37,error_38,error_39
    .dc.l error_40,error_41,error_42,error_43,error_44,error_45,error_46,error_47
    .dc.l error_48,error_49,error_50,error_51,error_52,error_53,error_54,error_55
    .dc.l error_56,error_57,error_58,error_59,error_60,error_61,error_62,error_63
    .dc.l error_64,error_65,error_66,error_67
_sys_nerr:
    .dc.l 68
