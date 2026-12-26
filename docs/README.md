# Script Smith Documentation

Script Smith is a script interpreter and automation tool for the Apple IIGS. It 
runs as a New Desk Accessory (NDA) under GS/OS and combines an editor, an
interactive shell, a log window, and loadable extensions.

## Background

Script Smith grew out of routine GS/OS work: changing code, copying files, and
installing or updating utilities often meant repeating the same steps by hand. I
wanted a way to record and repeat those steps consistently, so I built Script
Smith around plain-text scripts and loadable extensions.

I started working on Script Smith in 2023, but I ran into a roadblock and put it
on the shelf until I thought of a way to overcome the issues I was facing.

The command names show some influence from PowerShell, but that is mostly where
the similarity ends. Script Smith is designed for the Apple IIGS and its file
system.

## Chapters

Start here if you are new to Script Smith:

1. **[Installation](01-installation.md)** — install the NDA, support files, and
   optional components.
2. **[Getting Started](02-getting-started.md)** — learn the main window, basic
   script structure, variables, and result variables.
3. **[Your First Script](03-your-first-script.md)** — follow a complete
   create-edit-run example.
4. **[The Editor](04-the-editor.md)** — learn editor commands, shortcuts, and
   validation.

Use these chapters when writing and testing scripts:

- **[The Interactive Shell](05-the-interactive-shell.md)** — run single commands
  and test their results.
- **[Built-in Commands](06-built-in-commands.md)** — variables, control flow,
  logging, and error handling.
- **[The Expression Language](07-the-expression-language.md)** — operators,
  precedence, comparisons, and concatenation.
- **[Script Best Practices](08-script-best-practices.md)** — patterns for
  reliable, maintainable scripts.

## Extensions

- **[Extensions](extensions.md)** — overview of installed extension commands.
- **[Writing Your Own Extension](extensions-guide.md)** — build custom
  extensions.

See [Extensions](extensions.md) for the full command reference and links to each
extension chapter.

## Quick Facts

- Scripts are plain-text files with file type `$C6`, auxiliary type `$00FF`, and
  one command per line.
- `$name` substitutes a variable value.
- `set`, assignment syntax, conditions, loop conditions, and inline extension
  arguments evaluate expressions.
- Quote arguments containing spaces: `"my file"`.
- Built-in and extension command names may be abbreviated to a unique prefix.
- `$success`, `$error`, `$result`, and `$resultString` report the outcome of the
  last extension command.
- `#` starts a comment only as the first non-whitespace character; use
  full-line comments only.
- Every `if` block ends with `fi`.
- Every `while` loop ends with `done`.

## Command Conventions

- **Case-insensitive** — command and option names do not depend on case.
- **Command prefixes** — a unique prefix resolves to one command; for example,
  `copy` resolves to `copy-item`.
- **Option prefixes** — option names can be abbreviated when unique; for
  example, `-r` for `-recursive`.
- **Wildcards** — some extensions accept `*` for any run of characters and `?`
  for one character.

## Common Patterns

Create and inspect a variable:

```
declare string path ":hd:documents"
log "Path is {0}" $path
```

Choose between two actions:

```
if $count > 10
    log "Count is high: {0}" $count
else
    log "Count is low: {0}" $count
fi
```

Repeat a group of commands:

```
declare integer count 1

while $count <= 5
    log "Number: {0}" $count
    set count $count + 1
done
```

Check an extension result:

```
copy-item -source :a: -destination :b:
if $success == 1
    log "Copy succeeded"
else
    log "Copy failed; success={0} error={1}" $success $error
fi
```

A `$success` value of `0` does not necessarily mean `$error` is nonzero. The
extension decides whether a failed condition is an error and whether to report a
code.

## Testing

The scripts in `tests/scripts/` exercise the interpreter and extensions. They
create and delete their own files. By default they use the scratch location
`:sctest:`; the NuFX test uses `:sctest:nufxTest:`.

Before running tests, change the `topLevel` declaration at the top of each
script to a writable scratch folder or partition. Do not point tests at data you
want to keep.

## Getting Help

- **Command syntax** — see [Built-in Commands](06-built-in-commands.md) or the
  extension's chapter.
- **Syntax checking** — use **File → Validate** in the editor.
- **Trying a command** — open the **Shell** window and run it directly.
- **Debugging or style** — see
  [Script Best Practices](08-script-best-practices.md).
