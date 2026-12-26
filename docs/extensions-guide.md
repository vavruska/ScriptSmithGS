# Writing a Script Smith Extension

This guide shows the required pieces for building an extension and gives empty
skeletons you can copy. For an overview of what an extension is and how it
reports status to a script, see [Extensions](extensions.md).

## Resources your file must define

- `rSSExtension` (`$0001`, `$BEEF`) - Description record: version and the list of command resource IDs.
- `rCodeResource` (`1`, `2`, `3`, ...) - The compiled code for one command (one per command).
- `rCString` (matches each command ID) - The command name, e.g. `"my-command"`.
- `rText` (matches each command ID) - On-screen help text.
- `rTERuler` (matches each command ID) - TextEdit formatting for the help window.

The order of the IDs in `rSSExtension` must be `1, 2, 3, ...` and each
`rCodeResource` uses that same number.

## The C interface

`ssmith.h` defines the messages passed to an extension:

```c
#define SCRIPTSMITH_NAME "\pccv~Script Smith~NDA"

typedef struct {
    word pCount;
    word userId;
} ScriptSmithStartupMsgIn, *ScriptSmithStartupMsgInPtr;

typedef struct {
    word pCount;            /* must be set to 13 */
    word argc;
    const char **argv;      /* arguments, always text */
    word *argvType;         /* per-arg type: ARG_INT/ARG_LONG/ARG_STR/ARG_BIN */
    size_t *argvSize;       /* per-argument byte size (for ARG_BIN arguments) */
    bool dryRun;            /* true when Script Smith is only validating */
    bool debug;             /* debug logging enabled (debug on/off) */
    word success;           /* 1 = ok, 0 = failed (you set this) */
    unsigned long result;   /* command-specific result value */
    word resultType;        /* optional string result: set to ARG_STR */
    size_t resultSize;      /*   length of the string at resultData */
    void *resultData;       /*   the string itself */
    char *resultVarName;    /* variable to fill when resultType is ARG_BIN */
    word error;             /* 16-bit: 0 = no error; >=0x8000 internal,
                               <0x8000 GS/OS */
} ScriptSmithDataIn, *ScriptSmithDataInPtr;

typedef struct {
    word recvCount;
    word result;
} ScriptSmithDataOut, *ScriptSmithDataOutPtr;

typedef struct {
    word pCount;
    char *logMessage;
} ScriptSmithLogMsg, *ScriptSmithLogMsgPtr;

#define ssStartUp  0x8000
#define ssShutDown 0x8001
#define ssCommand  0x8002
#define ssLog      0x8003
#define ssEnd      0x8004

#define ARG_INT    1
#define ARG_LONG   2
#define ARG_STR    3
#define ARG_BIN    4
```

- `argv[0]` is the command name; your arguments start at `argv[1]`.
- `argv[i]` is always readable text. `argvType[i]` tells you when a value was
  a number (`ARG_INT`/`ARG_LONG`) so you can `atoi`/`atol` it.
- In `dryRun` mode (Script Smith validating a script) do not make any changes.

## Lifecycle

Script Smith sends each extension four requests over its lifetime: a start-up
request when its code is first loaded (the first time the extension is used),
a command request to run the command, an end request when a script run
finishes (so it can free per-run resources), and a shut-down request when the
NDA window is closed and the code is unloaded.

- `ssStartUp` - Called once when the extension is loaded (`dataIn` is a `ScriptSmithStartupMsgInPtr`).
- `ssCommand` - Run the command (`dataIn` is a `ScriptSmithDataInPtr`).
- `ssEnd` - Called when a script run ends, so the extension can free per-run resources.
- `ssShutDown` - Called when the extension is unloaded.

Return `0x8000` when you handle a request, `0` otherwise.

`entry()` must be the first function definition in the source file. The
compiled extension code resource has no `main`, so ORCA/C treats the first
routine in the source as the initial entry point called by Script Smith.
Globals, constants, and forward declarations may appear above it, but no other
function definitions.

## Skeleton: the extension module

```c
#pragma noroot

#include <types.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdarg.h>
#include <string.h>
#include <memory.h>
#include <orca.h>

#include "../../ssmith.h"        /* adjust the relative path as needed */

static word userID;
static char MY_NAME[] = "\pccv~Script Smith~my-command";

/* forward declarations */
pascal word requestHandler(word request, ScriptSmithDataInPtr dataIn,
                           ScriptSmithDataOutPtr dataOut);
void myCommand(ScriptSmithDataInPtr ssmith);
void startup(ScriptSmithStartupMsgInPtr dataIn);
void shutdown(void);
void end(void);

#pragma databank 1
void entry(void) {
    userID = MMStartUp();
    AcceptRequests((Pointer) &MY_NAME, userID, (WordProcPtr) &requestHandler);
}
#pragma databank 0

#pragma databank 1
pascal word requestHandler(word request, ScriptSmithDataInPtr dataIn,
                           ScriptSmithDataOutPtr dataOut) {
    word result = 0;

    switch (request) {
    case ssStartUp:
        startup((ScriptSmithStartupMsgInPtr) dataIn);
        result = 0x8000;
        break;
    case ssShutDown:
        shutdown();
        result = 0x8000;
        break;
    case ssEnd:
        end();
        result = 0x8000;
        break;
    case ssCommand:
        myCommand(dataIn);
        result = 0x8000;
        break;
    default:
        break;
    }
    return result;
}
#pragma databank 0

void startup(ScriptSmithStartupMsgInPtr dataIn) {
    userID = MMStartUp();
}

void shutdown(void) {
    AcceptRequests((Pointer) MY_NAME, userID, (WordProcPtr) NULL);
}

void end(void) {
    /* free per-run resources here */
}
```

## The result protocol

- `success` is `1` on success and `0` on failure.
- `error` is `0` on success. On failure it holds a 16-bit error code:
  extension internal errors start at `0x8000`; values below `0x8000` are
  reserved for GS/OS tool errors (for example, the value returned by
  `toolerror()`).
- `result` is a command-specific result value, such as a file type, size, or
  button number. It is not used for error codes.

Script Smith copies these into the built-in variables `$success`, `$error`,
and `$result` (see [Extensions](extensions.md)).

The shared extension error codes in `ssmith.h` are:

- `$8000` — Generic extension error
- `$8001` — Bad argument
- `$8002` — Missing argument
- `$8003` — Unsupported operation
- `$8004` — Required item or tool not found
- `$8005` — No match
- `$8006` — Result type mismatch
- `$8007` — External/engine error
- `$8008` — Operation canceled

Values below `$8000` are GS/OS tool errors. Use the value returned by
`toolerror()` directly.

To return a string as well, point `resultData` at your text, set `resultSize`
to its length, and set `resultType` to `ARG_STR`. Script Smith copies the text
and exposes it to the script as `$resultString` (it is empty when no string
result was produced):

```
static char resultText[64];

strcpy(resultText, "some text");
ssmith->resultType = ARG_STR;
ssmith->resultSize = strlen(resultText);
ssmith->resultData = resultText;
```

## Sending a log message to Script Smith

An extension reports messages to the Script Smith log window by sending the
`ssLog` request with a `ScriptSmithLogMsg` record. When debug mode is on,
Script Smith prefixes each log line with the current script line number.

The simplest form takes a plain string:

```c
void log(char *message) {
    ScriptSmithLogMsg dataIn;
    ScriptSmithDataOut dataOut;

    dataIn.pCount = 1;
    dataIn.logMessage = message;
    SendRequest(ssLog, stopAfterOne + sendToName,
                (Long) &SCRIPTSMITH_NAME, (Long) &dataIn, (ptr) &dataOut);
}
```

Call it with any message:

```c
log("my-command: something went wrong");
```

`ScriptSmithLogMsg` is declared in `ssmith.h`:

```c
typedef struct {
    word pCount;
    char *logMessage;
} ScriptSmithLogMsg, *ScriptSmithLogMsgPtr;
```

`ssLog` (`$8003`) is routed to Script Smith by name via `SCRIPTSMITH_NAME`, so the
request goes to the NDA regardless of which extension sent it.

## The resource file (`myExt.rez`)

```rez
#include "types.rez"

read rCodeResource ($00000001, convert, locked) "o:myCommand";

#define rSSExtension $BEEF

type rSSExtension {
start:
    integer = 0;                          /* version must be zero */
    integer = (list - start) / 8;         /* offset to start of commands */
list:
    integer = $$countOf(CommandArray);    /* number of commands */
    array CommandArray {
        hex longint;
    };
};

resource rSSExtension($00000001, $0000) {
    {
        $00000001, /* my-command */
    }
};

resource rCString ($00000001, $0000) {
    "my-command"
};

data rTERuler ($00000001) {
        $"0000 0000 4402 0000 0000 0000 0000 0000"
        $"0200 0000 0600 0000 1200 0000 7000 FFFF"
        $"FFFF FFFF FFFF FFFF 0000 0000 0000 0000"
        $"FFFF"
};

resource rText($00000001, $0000) {
    "my-command\n"
    "\nUsage\n"
    "	my-command [-foo] \"Path\"\n"
};
```

For more than one command, repeat the `rCodeResource`/`rCString`/`rTERuler`/
`rText` blocks with IDs `2`, `3`, ... and list them in `rSSExtension`. Each
command has its own source file and code resource, with its own `entry()` as
the first function definition in that file.

## Complete minimal example: `hello`

`hello.c`:

```c
#pragma noroot

#include <types.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdarg.h>
#include <string.h>
#include <memory.h>
#include <orca.h>

#include "../../ssmith.h"

static word userID;
static char MY_NAME[] = "\pccv~Script Smith~hello";
static char message[1024];

pascal word requestHandler(word request, ScriptSmithDataInPtr dataIn,
                           ScriptSmithDataOutPtr dataOut);
void hello(ScriptSmithDataInPtr ssmith);

#pragma databank 1
void entry(void) {
    userID = MMStartUp();
    AcceptRequests((Pointer) &MY_NAME, userID, (WordProcPtr) &requestHandler);
}
#pragma databank 0

static void logger(const char *format, ...) {
    va_list args;
    ScriptSmithLogMsg dataIn;
    ScriptSmithDataOut dataOut;

    va_start(args, format);
    vsnprintf(message, sizeof(message) - 1, format, args);
    dataIn.pCount = 1;
    dataIn.logMessage = message;
    SendRequest(ssLog, stopAfterOne + sendToName,
                (Long) &SCRIPTSMITH_NAME, (Long) &dataIn, (ptr) &dataOut);
    va_end(args);
}

void hello(ScriptSmithDataInPtr ssmith) {
    if (ssmith->argc >= 2) {
        logger("hello %s", ssmith->argv[1]);
    } else {
        logger("hello");
    }
    ssmith->success = 1;
    ssmith->error = 0;
    ssmith->result = 0;
}

#pragma databank 1
pascal word requestHandler(word request, ScriptSmithDataInPtr dataIn,
                           ScriptSmithDataOutPtr dataOut) {
    word result = 0;

    switch (request) {
    case ssStartUp:
        userID = MMStartUp();
        result = 0x8000;
        break;
    case ssShutDown:
        AcceptRequests((Pointer) MY_NAME, userID, (WordProcPtr) NULL);
        result = 0x8000;
        break;
    case ssEnd:
        result = 0x8000;
        break;
    case ssCommand:
        hello(dataIn);
        result = 0x8000;
        break;
    }
    return result;
}
#pragma databank 0
```

Use it from a script with:

```
hello world
log "done, success={0}" $success
```

## Tips

- The `#pragma noroot` directive at the top marks the module as not containing
  the program root (as needed for a loadable module). Wrap `entry` and
  `requestHandler` in `#pragma databank 1` / `#pragma databank 0`.
- Keep `entry()` as the first function definition in the file; there is no
  `main`, and the first routine is the initial entry point.
- `MMStartUp()` returns the extension's memory user ID; use it as the owner
  when allocating handles with `NewHandle`.
- Argument names/values are matched however you like (the bundled extensions
  match options case-insensitively and by prefix).
- Paths should be passed through `ExpandPathGS` and checked with
  `toolerror()` (it can return `$40` for bad path syntax).
- Report failures with `logger(...)`, set `success = 0`, and put the specific
  error in `error`. Use an `SS_ERR_*` code for extension-internal failures,
  or a GS/OS error code (below `0x8000`) for tool failures.
