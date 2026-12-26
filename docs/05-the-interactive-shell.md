# The Interactive Shell

The shell lets you run one command at a time without creating or editing a
script. It is useful for testing syntax, checking file state, and inspecting
extension results.

## Opening the Shell

From the main Script Smith window, press **Shell**. The shell window contains:

- A text area for output
- A command entry line
- An **Accept** button

Enter a command in the entry line, then press Enter or press **Accept**. The
command and its output are appended to the text area.

The shell keeps a history of the last 20 commands. Cycle through that history
with `OA-UpArrow` and `OA-DownArrow`.

Closing the shell discards shell variables and command history. Opening the
shell again starts a fresh variable block and empty history.

## Shell Commands

The shell accepts:

- The built-ins `declare`, `set`, `log`, and `help`
- Installed extension commands

It does not accept script-only control-flow commands:

- `if`
- `else`
- `fi`
- `while`
- `do`
- `done`

For those, use the editor. You can test the pieces of a script in the shell, but
the shell cannot execute a whole script or an `if`/`while` block.

## Variables

Shell variables work like script variables:

```
declare string name "World"
set name "Alice"
log "Hello, {0}!" $name
```

Variables created with `declare` are visible to later shell commands. You can
also use assignment syntax:

```
$count = 1
$count = $count + 1
log "Count: {0}" $count
```

The assignment target must already exist. For example:

```
declare integer count 0
$count = 10
```

## Extension Results

When an extension command runs, the shell updates the special result variables
just as a script run does:

- `$success` — `1` after success, `0` after failure
- `$error` — Error code chosen by the extension; `0` means no error was reported
- `$result` — Numeric result supplied by the extension
- `$resultString` — Text result supplied by the extension

This makes it easy to see exactly what a command returns:

```
get-item -exists :hd:somefile
log "success={0} error={1}" $success $error

get-item -eof :hd:somefile
log "EOF={0}" $result
```

A negative check such as `get-item -exists` on a missing file is not an error.
It sets `$success` to `0` and leaves `$error` at `0`.

## Help

With no argument, `help` lists the commands available from the shell:

```
help
```

With a command name, it shows help for that command:

```
help declare
help set
help log
help get-item
help copy-item
```

If the command is not available in the shell, or no help is installed for it,
the shell reports that no help is available.

## Testing Syntax

Use the shell to try a command's arguments and result variables before putting
it into a script:

```
declare string path ":sctest:shelltest.txt"
new-item -filetype 04 -path $path
log "created success={0} error={1}" $success $error

get-item -exists $path
log "exists success={0}" $success
```

If a command fails, inspect `$error` before adding the command to a script. Then
remove the test item:

```
remove-item -force -path $path
log "removed success={0} error={1}" $success $error
```

## Building Expressions

The shell is a good place to test expressions:

```
declare integer a 7
declare integer b 5
log "a + b = {0}" $a + $b
```

The `log` arguments are evaluated before formatting, so the output is:

```
a + b = 12
```

String concatenation works the same way:

```
declare string prefix ":hd:data:"
set path $prefix + "file.txt"
log "path={0}" $path
```

## Testing State

The shell is also useful for checking the current filesystem:

```
get-item -fileType :hd:myfile
log "type={0} success={1} error={2}" $result $success $error

get-item -access :hd:myfile
log "access={0}" $result
```

The result is a number, so you can compare it directly in a script:

```
get-item -fileType :hd:myfile
if $result == 0x04
    log "The file is a text file"
fi
```

## Practical Examples

### Create, inspect, and remove a file

```
declare string path ":sctest:shellfile.txt"
new-item -filetype 04 -path $path
log "create: success={0} error={1}" $success $error

get-item -eof $path
log "size={0}" $result

remove-item -force -path $path
log "remove: success={0} error={1}" $success $error
```

### Check for an existing file

```
get-item -exists :hd:important.txt
if $success
    log "Important file is present"
else
    log "Important file is missing"
fi
```

This block is not valid in the shell, but the first line is. Run `get-item` in
the shell, note `$success`, then use the same expression in a script.

### Try a copy command

```
new-item -filetype 04 :sctest:source.txt
copy-item -source :sctest:source.txt -destination :sctest:copy.txt
log "copy: success={0} error={1}" $success $error
get-item -exists :sctest:copy.txt
log "copy exists: {0}" $success
```

## Shell Limitations

- The shell is not a script editor.
- Control-flow commands are not available.
- Shell variables disappear when the shell closes.
- A command runs immediately; there is no dry-run mode.
- Output goes to the shell text area, not to a saved log file.

## Next Steps

- [Built-in Commands](06-built-in-commands.md) — variables, logging, and
  control flow.
- [The Expression Language](07-the-expression-language.md) — operators and
  result handling.
- [Extensions](extensions.md) — the task-specific commands available to both
  scripts and the shell.
