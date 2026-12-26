# Getting Started

This chapter covers the main Script Smith window, the shape of a script, and the
small amount of syntax needed to run your first useful script.

## The Main Window

When you open Script Smith from the Apple menu, the main window shows the list
of scripts stored in `*:System:ScriptSmith:Scripts:`.

The buttons are:

- **New** — Create a new script and open it in the editor.
- **Open** — Select a script from any folder and open it in the editor.
- **Edit** — Edit the selected script.
- **Execute** — Run the selected script.
- **Remove** — Delete the selected script after confirmation.
- **Shell** — Open the interactive shell.

The **Open** button in the main window is useful for scripts stored outside the
normal scripts folder. **Edit** and **Execute** work on the item selected in the
script list.

Only one secondary window can be open at a time: either the editor or the shell.
Closing the main Script Smith window closes whichever of those windows is open.

## Running a Script

There are three common ways to run a script:

1. **Main window** — select a script and press **Execute**.
2. **Editor** — use **File → Execute** while the script is open.
3. **Finder** — double-click a script file with type `$C6` and auxiliary type
   `$00FF`.

When a script launched from the Finder runs, prefix 8 is set to the folder that
contains the script. That lets a distributed script refer to files beside it
with paths like `8:data.txt`.

Script Smith plays the **Task Completed** sound when a script finishes
successfully and **Task Failure** when it stops on an error. You can change these
sounds with the Sound Control Panel.

Output from the `log` command is written to the log window. The log opens only
if the script produces output; it remains open until you press **Done** or save
it with the log window's **Save** button. The completion or failure sound still
plays even when the log window does not open.

## A Script Is a List of Commands

A script is a plain text file with one command per line. A line can be:

- A built-in command, such as `declare`, `set`, `if`, or `log`
- An extension command, such as `new-item`, `get-item`, or `copy-item`
- A variable assignment, such as `$count = $count + 1`
- A comment line beginning with `#`

A line is a comment only when its first non-whitespace character is `#`.
Inline comments after a command are not supported: a `#` later on the line is
treated as ordinary text.

```
# A full-line comment
declare string name "World"
log "Hello, {0}!" $name
```

## Commands and Arguments

Arguments are normally separated by spaces. If an argument contains spaces, put
it in quotes:

```
log "This is one argument"
log This is four arguments
```

Inside a quoted string, a backslash escapes the next character. The supported
escapes include `\"`, `\\`, `\r`, `\n`, `\t`, `\b`, `\f`, and `\a`.

Command names, including extension command names, may be abbreviated to a unique
prefix. For example, `copy` resolves to `copy-item` and `new` resolves to
`new-item`. An exact command name wins; an ambiguous prefix is an error.

## Variables

Variables hold values used by commands and expressions. Declare a variable
before assigning to it:

```
declare string name "World"
declare integer count 0
declare longint big 1000000
```

Then use the value with a `$` prefix:

```
log "Name: {0}" $name
$count = $count + 1
log "Count: {0}" $count
```

Variable names:

- Begin with a letter
- Contain only letters and digits
- Can be up to 14 characters long
- Are case-sensitive as written, though commands are case-insensitive

The basic types are:

- `integer` — 16-bit signed integer.
- `longint` — 32-bit signed integer.
- `string` — Text, up to 255 characters.
- `binary` — Byte data; the declare parameter is its reserved size.

## Assignment

The `set` command assigns a value to an existing variable:

```
set name "Alice"
set count $count + 1
```

You can also use assignment syntax:

```
$name = "Alice"
$count = $count + 1
```

Both forms evaluate the right-hand side and store the result in the variable.
A bare assignment to an undeclared variable is reported and skipped.

## Control Flow

`if`, `while`, and `do/while` evaluate expressions:

```
declare integer count 0
while $count < 3
    log "Count: {0}" $count
    $count = $count + 1
done

if $count == 3
    log "Counted to three"
else
    log "Unexpected count"
fi
```

Variables declared inside an `if` branch or loop body are local to that block.
While-loop bodies start with a fresh scope on each iteration. Variables declared
in an enclosing block remain visible inside nested blocks.

## Expressions

Expressions appear in assignments, `if` conditions, loop conditions, and
extension arguments. They support arithmetic, string concatenation,
comparisons, and substring tests:

```
set total $count * 2
set path ":hd:data:" + $filename
if $count > 0
    log "Count is positive"
fi
```

The `+` operator performs arithmetic when both operands are numeric. If either
operand is a string, it concatenates the two values as text.

## Result Variables

After an extension command runs, Script Smith updates four special variables:

- `$success` — `1` after success, `0` after failure.
- `$error` — Error code chosen by the extension; `0` means no error was
  reported.
- `$result` — Numeric result supplied by the extension.
- `$resultString` — Text result supplied by the extension.

A `$success` value of `0` does not necessarily mean `$error` is nonzero. The
extension decides whether the condition is an error and which code, if any, to
report. See the individual extension chapters.

Use these variables to react to a command:

```
new-item -filetype 06 :hd:testfile
if $success == 1
    log "Created testfile"
else
    log "Create failed, error {0}" $error
fi
```

You can also assign an extension result directly when the extension returns a
result and its result kind matches the variable type:

```
$name = extension-command ...
```

See the individual extension chapters for the result type.

## Extensions

Extensions add task-specific commands without changing the interpreter. Common
examples include:

- `new-item` — create files and folders
- `copy-item` — copy files and folders
- `remove-item` — delete files and folders
- `get-item` — inspect file information
- `file-io` — read and write file contents
- `message-box` — display dialogs
- `cadius` — manage ProDOS disk images
- `mount-it` — mount and unmount disk images with MountIt
- `nufx` — work with NuFX archives

Extension command names may be abbreviated to a unique prefix, just like
built-in command names. An exact name wins over a prefix, and an ambiguous
prefix is an error.

Every extension has its own chapter in the Extensions reference.

## Shell-Only Help

The interactive shell has a `help` command. With no argument it lists the
commands available from the shell. With an argument, for example:

```
help log
```

it displays help for that command. Script commands that are not shell-safe, such
as `if` and `while`, are not listed for shell use.

## Syntax Rules to Remember

- One command per line.
- Use quotes for arguments containing spaces.
- Comments must be on their own line: `#` is only recognized as the first
  non-whitespace character.
- Declare variables before assigning to them.
- Close every `if` with `fi`.
- Close every `while` loop with `done`.
- Extension failures stop the script by default; see `onerror` in
  [Built-in Commands](06-built-in-commands.md).

## Next Steps

Work through [Your First Script](03-your-first-script.md) for a guided example,
or see [The Editor](04-the-editor.md) for editing commands and shortcuts.
