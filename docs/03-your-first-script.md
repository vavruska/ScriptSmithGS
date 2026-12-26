# Your First Script

This chapter walks through a small, complete script and then shows how to
develop it with the editor and shell.

## Start With a Hello Script

1. Open Script Smith from the Apple menu.
2. Press **New**.
3. Enter a valid GS/OS script name, such as `Hello`.

The editor opens with an unsaved, empty script. Script Smith assigns the file
type `$C6` and auxiliary type `$00FF` the first time you save it.

Type this script in the editor:

```
declare string name "World"
log "Hello, {0}!" $name
```

4. Save with **File → Save** or `OA-S`.
5. Run with **File → Execute**.

The log window should show:

```
Hello, World!
```

The editor's **Execute** command requires all changes to be saved before
running.

## Look at What Happened

The script does three things:

1. Creates a string variable named `name`.
2. Assigns it the text `World`.
3. Uses `log` to print a formatted line.

The `{0}` in the `log` format string is replaced by the first argument after the
format string. `$name` substitutes the value of the `name` variable.

## Test Pieces in the Shell

The shell is useful for trying commands before putting them in a script.

1. Return to the main window and press **Shell**.
2. Enter:
   ```
   declare string greeting "Howdy"
   ```
3. Press **Accept** (or press Enter in the shell line).
4. Enter:
   ```
   log "{0}, partner!" $greeting
   ```
5. Press **Accept**.

The shell output shows:

```
Howdy, partner!
```

Shell variables last for the current shell session. They are separate from the
variables created by a script run and disappear when the shell closes.

The shell allows the `declare`, `log`, `set`, and `help` built-ins, plus
extension commands. Control-flow commands such as `if` and `while` are not
shell commands; use them in scripts.

## Build a Useful Script

Now create a script that does real file work. It will create a scratch folder,
write a text file, inspect it, and remove the folder when it succeeds.

In the main window, press **New** and name the script `FirstFileWork`.

Type:

```
# Change :sctest: to a valid disk on your system.
declare string folder ":sctest:FirstWork:"
declare string file
declare integer ref
set file $folder + "note.txt"

new-item -directory -parent -path $folder
if $success == 0
    log "Could not create folder, error {0}" $error
    exit
fi

new-item -filetype 04 -path $file
if $success == 0
    log "Could not create file, error {0}" $error
    exit
fi

file-io open -path $file -write -overwrite
if $success == 0
    log "Could not open file, error {0}" $error
    exit
fi
$ref = $result

file-io write -ref $ref -string "Hello from Script Smith." -newline
if $success == 0
    log "Could not write file, error {0}" $error
    file-io close -ref $ref
    exit
fi

file-io close -ref $ref
log "Wrote note.txt to {0}" $file
```

Press **File → Validate** first. Validate checks syntax, command names, option
names, and variable names, but it does not write files. Then use
**File → Execute**.

## What the Script Shows

- Variables can be initialized when declared.
- `$success` tells you whether the command considered the operation successful.
- `$error` may contain an extension-reported error code; it is not guaranteed to
  be nonzero just because `$success` is `0`.
- `exit` stops the script when continuing would not make sense.
- The `file-io` extension returns a reference number in `$result`.
- `$result` is used as an argument to the next `file-io` command.

Change `":sctest:FirstWork:"` to a scratch folder that exists on your system
before running the example.

## Inspect and Clean Up

After the script runs, verify the file:

```
get-item -eof :sctest:FirstWork:note.txt
log "Size: {0}" $result
```

Then remove the test folder:

```
remove-item -recursive -force -hidden :sctest:FirstWork
```

The `-hidden` flag also removes invisible items. `-force` clears restrictive
access bits when possible and ignores missing paths.

## Understanding Errors

A failed extension command normally stops the script. The log tells you the
line and error code:

```
stopping on error (line 7, error $0046)
```

`$0046` is `fileNotFound`. Other common codes include `$0044` for
`pathNotFound` and `$0047` for an existing name when a create cannot overwrite
it.

You can deliberately let a command fail and continue:

```
onerror continue
remove-item :sctest:not-there
log "Cleanup attempt returned success={0}, error={1}" $success $error
```

`onerror continue` is useful for cleanup. Use it narrowly; returning to the
default `stop` mode is usually safer.

## Add Comments and Structure

Scripts are easier to maintain when you organize them into steps:

```
# 1. Set up the paths.
declare string folder ":sctest:FirstWork:"
declare string file
declare integer ref
set file $folder + "note.txt"

# 2. Create the scratch folder.
new-item -directory -parent -path $folder

# 3. Write the data.
new-item -filetype 04 -path $file
```

Remember that `#` is only a comment at the start of a line. Put comments on
their own line, not after a command.

## Next Steps

- [The Editor](04-the-editor.md) explains editor commands and shortcuts.
- [The Interactive Shell](05-the-interactive-shell.md) shows how to test
  commands and inspect variables.
- [Built-in Commands](06-built-in-commands.md) is the interpreter reference.
- The Extensions reference describes commands such as `new-item`, `get-item`,
  `remove-item`, and `file-io`.
