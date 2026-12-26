# Script Best Practices

This chapter collects patterns for writing scripts that are easy to read, easy
to debug, and safe to run more than once.

## Design the Script First

Before writing commands, decide:

1. What inputs the script needs.
2. What files or folders it may change.
3. What should happen if a step fails.
4. What cleanup must run.
5. What the script should log.

A short plan in comments makes the script easier to follow:

```
# Copy release files to the scratch folder.
# Verify the copy.
# Remove the temporary folder on success.
```

Keep one logical action per line. If a step is hard to describe, split it into
smaller steps.

## Use Meaningful Names

Variable names may contain only letters and digits, begin with a letter, and be
up to 14 characters long. Use camelCase rather than underscores:

```
# Good
declare string sourcePath ":hd:release"
declare integer retryCount 0

# Less clear
declare string x ":hd:release"
declare integer c 0
```

Short names such as `i`, `j`, and `n` are fine for small loop counters. Avoid
names that look like digits, such as `l` or `O`.

## Initialize Variables

Declare variables before using them. Initialize counters and accumulators:

```
declare integer count 0
declare integer total 0

while $count < 10
    set total $total + $count
    set count $count + 1
done

log "total={0}" $total
```

An assignment to an undeclared variable is reported and skipped, so the rest of
the script can silently use the wrong value.

## Understand Scope

Each `if` branch and loop body has its own variable scope. A variable declared
inside a branch disappears when the branch ends.

Declare variables in the outer scope when they must survive a block:

```
declare string status "unknown"

if $success == 1
    set status "ready"
else
    set status "failed"
fi

log "status={0}" $status
```

Do not rely on a variable declared inside a loop to exist after the loop:

```
# lastValue disappears when the while body ends
while $count < 3
    declare string lastValue "pass"
    set count $count + 1
done
```

Instead, declare it in the root scope and assign it inside the loop.

## Handle Errors Deliberately

The default mode is `onerror stop`. A failing extension command stops the
script. This is usually the right behavior because it prevents later commands
from operating on incomplete data.

Check `$success` when a failure has a useful recovery path:

```
copy-item -source ":hd:release:file.txt" -destination ":backup:"
if $success == 0
    log "Copy failed, error {0}" $error
    exit
fi
```

Use `exit` when the rest of the script depends on the failed step:

```
new-item -filetype 06 ":hd:data:output"
if $success == 0
    log "Could not create output, error {0}" $error
    exit
fi
```

Use `onerror continue` only for a specific risky command, such as cleanup:

```
onerror continue
remove-item -recursive -force -hidden ":sctest:temp"
onerror stop
```

Returning to `stop` prevents later unexpected failures from being silently
skipped.

## Distinguish Failure From a Negative Check

Some commands intentionally report a false condition without an error. For
example:

```
get-item -exists ":hd:maybe.txt"
log "success={0} error={1}" $success $error
```

If the file is missing, `$success` is `0` and `$error` remains `0`. This is a
negative check, not an extension failure.

Check both when the distinction matters:

```
get-item -exists ":hd:maybe.txt"
if $success == 0
    if $error == 0
        log "File is simply missing"
    else
        log "Could not inspect file, error {0}" $error
    fi
fi
```

## Validate Before Running

Use **File → Validate** after every substantial edit. Validate checks:

- Command names and unique prefixes
- Required and unknown options
- Variable names used in assignments
- Mismatched `fi`, `done`, or `while`
- Extension command arguments in dry-run mode

Validate does not execute runtime branches or prove that a path is valid. Still,
it catches many mistakes before they touch files.

## Test in Small Steps

Use the shell to test one command at a time:

```
declare string path ":sctest:testfile"
new-item -filetype 04 -path $path
log "success={0} error={1}" $success $error
```

Then inspect the result:

```
get-item -exists $path
log "exists success={0}" $success

get-item -eof $path
log "size={0}" $result
```

Once the command works, move it into the script. This is faster than repeatedly
running a large script to find one bad argument.

## Use Debug Logging

Enable `debug` when a script is hard to follow:

```
debug on
log "starting"
set count 10
debug off
```

Debug output includes the script line number and the command being executed. It
is especially useful with loops and nested blocks.

For temporary diagnosis, log key values:

```
declare string sourcePath ":hd:input"
declare string destPath ":hd:output"

log "source={0}" $sourcePath
log "dest={0}" $destPath
copy-item -source $sourcePath -destination $destPath
log "copy success={0} error={1}" $success $error
```

Remove or reduce debug logging once the script works.

## Make Paths Explicit

Quote paths that contain spaces:

```
copy-item -source ":hd:my documents:file.txt" -destination ":backup:"
```

Build paths in separate steps so they are easy to inspect:

```
declare string folder ":hd:data:"
declare string name "report.txt"
declare string path
set path $folder + $name
log "path={0}" $path
```

Avoid invisible assumptions about the current prefix. When a script is launched
from the Finder, prefix 8 is set to the folder containing the script:

```
get-item -exists 8:data.txt
if $success == 1
    log "Local data file found"
fi
```

This is useful for script packages, but be explicit when a script may also be
run from the Script Smith script list.

## Make Scripts Repeatable

A script should be safe to run again. Common techniques:

- Create parent folders with `new-item -parent`.
- Use `copy-item -force` when overwrite is intended.
- Use `remove-item -force` for cleanup and tolerate a missing path.
- Remove temporary folders at the end.

Example:

```
declare string tempFolder ":sctest:ReportTemp:"

new-item -directory -parent -path $tempFolder
if $success == 0
    log "Could not create temp folder, error {0}" $error
    exit
fi

# Build the report here.

onerror continue
remove-item -recursive -force -hidden $tempFolder
onerror stop
```

If cleanup is essential, check `$success` instead of silently continuing.

## Use Loops for Repetition

Prefer a loop over repeating nearly identical commands:

```
declare integer count 1

while $count <= 5
    set fileName ":sctest:file" + $count + ".txt"
    new-item -filetype 04 -path $fileName
    set count $count + 1
done
```

Keep the loop body focused. If it becomes large, move detailed work into clearly
commented sections or use a separate script.

## Prefer Intermediate Variables

Long expressions are harder to read and debug. Split them into named steps:

```
# Instead of one long expression:
set total $hours * $rate + $bonus - $deduction

# Use named steps:
declare integer gross
declare integer net

set gross $hours * $rate
set net $gross + $bonus
set net $net - $deduction
```

This also makes error messages easier to interpret.

## Avoid Deep Nesting

Deep nesting is hard to read. Use flags or early exits:

```
declare integer valid 1

get-item -exists ":hd:input"
if $success == 0
    set valid 0
    log "Input is missing"
fi

if $valid == 1
    # Continue with the main work.
    log "Input ready"
fi
```

For a simple two-condition test, nested `if` blocks are fine:

```
if $age >= 18
    if $age <= 65
        log "Working age"
    fi
fi
```

For more conditions, consider multiple `if` blocks or a status variable.

## Use Comments for Intent

Comments should explain why, not restate the command:

```
# The report must exist before the archive step.
get-item -exists ":hd:report.txt"
if $success == 0
    log "Report is missing"
    exit
fi
```

Avoid inline comments. A `#` starts a comment only at the beginning of a line,
so put comments on their own line:

```
# This is a full-line comment.
log "ready"
```

## Check Results Before Continuing

Do not assume that a command succeeded. Check `$success` and, when useful,
`$result` or `$resultString`:

```
declare integer ref
file-io open -path ":hd:data:log.txt" -write -overwrite
if $success == 0
    log "Could not open log, error {0}" $error
    exit
fi
$ref = $result

file-io write -ref $ref -string "started" -newline
if $success == 0
    log "Could not write log, error {0}" $error
fi

file-io close -ref $ref
```

The example closes the file even if the write fails. Cleanup should not depend
on earlier success unless the handle is invalid.

## Common Patterns

### Early exit

```
get-item -exists ":hd:required.txt"
if $success == 0
    log "Required file is missing"
    exit
fi
```

### Retry-style loop

```
declare integer attempts 0
declare integer done 0

do
    set attempts $attempts + 1
    copy-item -source ":hd:source" -destination ":backup:source"
    if $success == 1
        set done 1
    fi
    if $attempts >= 3
        set done 1
    fi
while $done == 0
```

### Cleanup with a guard

```
onerror continue
remove-item -recursive -force -hidden ":sctest:temp"
onerror stop
```

### Report a summary

```
declare integer copied 0
declare integer failed 0

copy-item -source ":hd:a.txt" -destination ":backup:a.txt"
if $success == 1
    set copied $copied + 1
else
    set failed $failed + 1
fi

log "copied={0} failed={1}" $copied $failed
```

## Keep the Script Maintainable

- Group related commands under comment headers.
- Use consistent indentation inside `if` and loop bodies.
- Keep lines short enough to read in the editor.
- Avoid repeating the same path literal; store it in a variable.
- Avoid changing the meaning of a variable halfway through the script.
- Remove temporary debug logging before release.

A well-structured script is easier to fix when GS/OS returns an unexpected
error.

## Next Steps

- [Built-in Commands](06-built-in-commands.md) — exact syntax and behavior.
- [The Expression Language](07-the-expression-language.md) — operators,
  precedence, and type rules.
- [Extensions](extensions.md) — task-specific commands and their result
  variables.
