#ifndef __SCRIPTSMITH_H__
#define __SCRIPTSMITH_H__

#include <stdbool.h>
#define SCRIPTSMITH_NAME "\pccv~Script Smith~NDA"

// argvType values for the parallel argvType array in ssmithMsg.
// argv[] is always readable text. ARG_INT/ARG_LONG mark an arg that
// represents a number (so the receiver knows to parse it with atoi/atol
// rather than treat it as a string); ARG_STR is a plain string.
#define ARG_INT   1
#define ARG_LONG  2
#define ARG_STR   3
#define ARG_BIN   4

/* Case-insensitive option/prefix match used by the extensions. A bare "-",
 * which is a prefix of every option, must never match an option. */
#define strncasecmpOpt(arg, flag, n) \
    ((arg)[0] == '-' && (arg)[1] != '\0' && \
     strncasecmp((arg), (flag), (n)) == 0)


/* Extension error codes.  A zero error means success.  Values below 0x8000
 * are reserved for GS/OS tool errors; extension-internal errors start at
 * 0x8000. */
#define SS_ERR_BASE          0x8000
#define SS_ERR_GENERIC       0x8000
#define SS_ERR_BAD_ARG       0x8001
#define SS_ERR_MISSING_ARG   0x8002
#define SS_ERR_UNSUPPORTED   0x8003
#define SS_ERR_NOT_FOUND     0x8004
#define SS_ERR_NO_MATCH      0x8005
#define SS_ERR_RESULT        0x8006
#define SS_ERR_EXTERNAL      0x8007
#define SS_ERR_CANCELED      0x8008


typedef struct {
    word pCount;
    word userId;
} ScriptSmithStartupMsgIn, *ScriptSmithStartupMsgInPtr;

typedef struct {
    word pCount;        /* must be set to 13*/
    word argc;
    const char **argv;
    word *argvType;
    size_t *argvSize;   /* per-argument byte size (for ARG_BIN arguments) */
    bool dryRun;
    bool debug;         /* debug logging enabled (debug on/off) */
    word success;           /* 1 = command succeeded, 0 = failed */
    unsigned long result;   /* command-specific result value (32-bit) */
    word resultType;
    size_t resultSize;
    void *resultData;
    char *resultVarName;/* variable to fill when resultType is ARG_BIN */
    word error;             /* 16-bit: 0 = no error; >=0x8000 extension
                               error, <0x8000 GS/OS tool error */
} ScriptSmithDataIn, *ScriptSmithDataInPtr;

typedef struct {
    word recvCount;
    unsigned long result;
} ScriptSmithDataOut, *ScriptSmithDataOutPtr;

typedef struct {
    word pCount;        /* must be set to 1*/
    char *logMessage;
} ScriptSmithLogMsg, *ScriptSmithLogMsgPtr;

#define ssStartUp 0x8000
#define ssShutDown 0x8001
#define ssCommand 0x8002
#define ssLog 0x8003
#define ssEnd 0x8004

#endif
