# Built-in Commands and Variables

Built-in commands are part of the Script Smith interpreter. They create and
change variables, control execution, write log output, and adjust error
handling. Extension commands add task-specific behavior; see
[Extensions](extensions.md) for those.

## Quick Reference

- `declare` — Create a variable.
- `set` — Evaluate an expression and store it in an existing variable.
- `if / else / fi` — Run one of two blocks conditionally.
- `while / done` — Repeat a block while a condition is true.
- `do / while` — Run a block once, then repeat while a condition is true.
- `exit` — Stop the script immediately.
- `getbit` — Read one bit from an integer or longint variable.
- `setbit` — Set or clear one bit and store the updated value.
- `length` — Store the length of a string variable.
- `substring` — Store a portion of a string variable.
- `log` — Write a formatted line to the log.
- `onerror` — Choose whether extension failures stop the script.
- `debug` — Turn per-command debug logging on or off.

Command names may be abbreviated to any unique prefix. An exact match wins when
one name is a prefix of another. For example, `dec` and `decl` resolve to
`declare`; `sub` and `substr` resolve to `substring`. An ambiguous prefix is an
error.

Extension commands use the same rule. For example, `copy` resolves to
`copy-item` and `new` resolves to `new-item`. See
[Extensions](extensions.md) for extension command names.

A `#` starts a comment only when it is the first non-whitespace character on the
line. Inline comments are not supported; a `#` later on the line is treated as
ordinary text.

## Variables and Scopes

Script variables are stored in blocks. The script begins with a root block.
Each `if` branch, `while` body, and `do` body creates a new block.

Rules:

- Variables declared in the root block remain visible throughout the script.
- Variables declared inside a block disappear when that block ends.
- A `while` or `do` body starts with a fresh block on every iteration.
- An inner block can read variables declared by enclosing blocks.
- Special variables such as `$success` are always available and cannot be
  shadowed.

A useful pattern is to declare counters and result variables in the root scope:

```
declare integer count 0
declare integer total 0
declare string status "not started"

while $count < 3
    set count $count + 1
    set total $total + $count
done

set status "done"
log "total={0} status={1}" $total $status
```

## declare

```
declare <type> <name> [value]
```

Create a variable in the current scope.

Type names may also be abbreviated:

- `integer` or `int` — 16-bit signed integer
- `longint` or `long` — 32-bit signed integer
- `string` or `str` — Text, up to 255 characters
- `binary` or `bin` — Byte data; the parameter is its reserved size

Variable names:

- Start with a letter
- Contain only letters and digits
- Can be up to 14 characters long

Examples:

```
declare integer count 0
declare longint total 0
declare string message "Ready"
declare binary data 256
```

For `binary` variables, the third parameter is the reserved size in bytes. It is
not an initial value.

The optional initial value is a simple value, not a compound expression. To
build a value, declare the variable first, then use `set` or assignment syntax.
A string without an initial value is blank:

```
declare string path ":hd:folder:"
declare string file
set file $path + "file.txt"
```

Avoid declaring the same name twice in the same scope. Use `set` or assignment
syntax to change an existing variable instead.

## set

```
set <name> <expression>
```

Evaluate an expression and store the result in an existing variable. The `set`
keyword is optional when the target name begins with `$`:

```
set count $count + 1
$count = $count + 1
```

Both forms are equivalent. Spaces around `=` are optional in assignment syntax.
A single `=` means assignment; `==` is comparison.

If the variable does not exist, the assignment is reported and skipped:

```
declare integer x 0
$x = 5
$x = $x * 2
log "x={0}" $x
```

## if / else / fi

```
if <expression>
    # commands when true
else
    # commands when false, optional
fi
```

The condition is true when the evaluated expression is non-empty and not the
text `"0"`. Comparisons return `1` for true and `0` for false.

`else` is optional, every `if` must end with `fi`, `if` blocks can be nested,
and each branch has its own variable scope.

```
declare integer age 25

if $age >= 18
    log "Adult"
else
    log "Minor"
fi
```

There are no `&&` or `||` operators. Use nested `if` blocks for logical AND:

```
if $age >= 18
    if $age <= 65
        log "Working age"
    fi
fi
```

Use two sequential `if` blocks for logical OR when that is clearer:

```
if $status == "ready"
    log "Ready"
fi

if $status == "waiting"
    log "Waiting"
fi
```

## while / done

```
while <expression>
    # commands repeated while true
done
```

The condition is evaluated at the start of each pass. If it is false on the
first test, the body does not run. Each iteration starts with a fresh variable
scope.

```
declare integer count 0

while $count < 5
    log "Count: {0}" $count
    set count $count + 1
done
```

Make sure something in the loop changes the condition, or the loop will not end.

## do / while

```
do
    # commands run at least once
while <expression>
```

The condition is evaluated at the end. The body always runs once. There is no
separate `done`; the `while` line ends the loop.

```
declare integer tries 0

do
    log "Attempt: {0}" $tries
    set tries $tries + 1
while $tries < 3
```

## exit

```
exit
```

Stop the script immediately. `exit` takes no parameters. Use it when continuing
would be unsafe or meaningless:

```
declare string path ":hd:data:config.txt"

get-item -exists $path
if $success == 0
    log "Configuration file is missing"
    exit
fi

log "Configuration found"
```

By default, a failing extension command already stops the script. Use `exit`
for an explicit decision based on a negative check or an error you chose to
continue past.

## getbit

```
getbit <variable> <bit_position> <result_variable>
```

Read one bit from an integer or longint variable. The position is zero-based and
can range from 0 to 31. The result is `1` when the bit is set and `0` when it is
clear.

Use variable names without `$`; the command operates on variables, not their
current values:

```
declare integer flags 5
declare integer bit0
declare integer bit1
declare integer bit2

getbit flags 0 bit0
getbit flags 1 bit1
getbit flags 2 bit2

log "bits: {0} {1} {2}" $bit0 $bit1 $bit2
```

For `flags = 5`, the output is `bits: 1 0 1`.

## setbit

```
setbit <variable> <bit_position> <bit_value> <result_variable>
```

Set or clear one bit and store the updated value in the result variable. The
source variable is not modified.

The bit value must be `0` or `1`:

```
declare integer flags 0
declare integer newFlags

setbit flags 0 1 newFlags
setbit flags 2 1 newFlags
log "flags={0}" $newFlags
```

The output is `flags=5`.

## length

```
length <string_variable> <result_variable>
```

Store the number of characters in a string variable. Use variable names without
`$`:

```
declare string message "Hello World"
declare integer size

length message size
log "size={0}" $size
```

The result is an integer value in the result variable.

## substring

```
substring <string_variable> <startPos> <endPos> <result_variable>
```

Extract part of a string. Positions are one-based and inclusive. A start
position of `0` means the beginning; an end position of `0` means the end.

Use variable names without `$` for the source and result variables. Position
expressions may use literals, numeric variables, and simple `+`/`-`
expressions.

```
declare string text "Hello World"
declare string word1
declare string word2
declare string prefix
declare string suffix
declare integer adjusted

substring text 1 5 word1
substring text 7 11 word2
substring text 0 5 prefix
substring text 7 0 suffix

set adjusted 7
substring text $adjusted 0 prefix

log "word1={0}" $word1
log "word2={0}" $word2
log "prefix={0}" $prefix
log "suffix={0}" $suffix
```

A `substring` error is treated as a script error and stops the script. In
validate mode, the command checks argument and variable validity but does not
check positions against the actual string value.

## log

```
log "<format>" [arg0 arg1 ...]
```

Write a formatted line to the log window. `{0}` is replaced by the first
argument, `{1}` by the second, and so on.

```
declare string name "Alice"
declare integer score 95

log "Name: {0}, Score: {1}" $name $score
```

Arguments are evaluated before formatting:

```
declare integer a 7
declare integer b 5
log "a + b = {0}" $a + $b
```

Output:

```
a + b = 12
```

A placeholder with no matching argument is reported as a `log` error. Extra
arguments beyond the highest placeholder are also reported.

## onerror

```
onerror stop
onerror continue
```

Control what happens when an extension command fails with a real error
(`$error != 0`).

- `stop` is the default. The script stops immediately.
- `continue` skips the failed command and continues with the next line.

The setting applies to extension commands, including extension assignments. It
does not apply to built-in commands. It is reset to `stop` at the start of each
script.

Negative checks are not errors. For example, `get-item -exists` on a missing
file sets `$success` to `0` but leaves `$error` at `0`, so `onerror stop` does
not stop the script.

```
onerror continue
copy-item -source :missing -destination :dest
log "copy result: success={0} error={1}" $success $error
```

Use `onerror continue` narrowly, especially for cleanup. Return to `stop` when
the risky part is finished:

```
onerror continue
remove-item -force -path :sctest:temp
onerror stop
```

## debug

```
debug on
debug off
```

Turn per-command logging on or off. When debug is on, each executed command is
written to the log with its line number. Debug is off by default and resets to
off at the start of each script.

```
debug on
declare integer count 0
set count 10
log "count={0}" $count
debug off
```

Use debug for large scripts or when an error's line number is not enough.

## Special Variables

After an extension command runs, these variables are updated:

- `$success` — `1` after success, `0` after failure.
- `$error` — `0` on success; otherwise a 16-bit error code. GS/OS errors are
  below `$8000`; extension errors are `$8000` and above.
- `$result` — Numeric result returned by the extension, if any.
- `$resultString` — Text result returned by the extension, if any.

Before an extension command runs, the defaults are:

```
$success = 1
$error = 0
$result = 0
$resultString = ""
```

Example:

```
get-item -fileType :hd:myfile
if $success == 1
    log "file type={0}" $result
else
    log "get-item failed, error={0}" $error
fi
```

Some extension commands return a string instead of a numeric result. In that
case, `$resultString` contains the value and `$result` may remain `0`.

## Assignment From Extensions

Assignment syntax can store an extension result directly:

```
$name = extension-command arguments
```

The extension must return a result, and the result kind must match the target
variable type:

- A string result is stored from `$resultString`.
- A numeric result is stored from `$result`.
- Binary results are not supported by direct assignment.

See the individual extension chapters for their result types.

## Variable Substitution

Use `$name` to substitute the current value of a variable. Substitution happens
after a line is split into arguments, so a variable value containing spaces
becomes one argument only if the surrounding argument was quoted.

```
declare string path ":hd:my data"
log "path={0}" $path
```

Avoid relying on a variable value to introduce new command syntax. Build
complete argument strings when needed and pass them as quoted arguments.

## Validate Mode

Editor **Validate** runs the script in dry-run mode. It:

- Parses syntax and block structure.
- Resolves command names and prefixes.
- Checks required parameters and variable names.
- Passes `dryRun` to extensions so they can validate without modifying files.
- Does not evaluate runtime conditions or execute branches.

Use Validate early and often. Runtime errors still require an actual run.

## Next Steps

- [The Expression Language](07-the-expression-language.md) — operators,
  precedence, and type behavior.
- [Extensions](extensions.md) — commands for files, dialogs, archives, and
  system settings.
