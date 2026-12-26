# Extensions

An extension is a loadable file that adds commands to the Script
Smith scripting language. Extensions are the way authors add new functionality to
Script Smith. When a script line does not match a built-in command, Script
Smith looks for an extension with that command name and dispatches to it.

## Extension reference

- [babelfish](extensions-babelfish.md)
- [balloon](extensions-balloon.md)
- [cadius](extensions-cadius.md)
- [change-item](extensions-change-item.md)
- [copy-item](extensions-copy-item.md)
- [eol-convert](extensions-eol-convert.md)
- [file-io](extensions-file-io.md)
- [get-filehash](extensions-get-filehash.md)
- [get-item](extensions-get-item.md)
- [message-box](extensions-message-box.md)
- [mount-it](extensions-mount-it.md)
- [new-item](extensions-new-item.md)
- [nufx](extensions-nufx.md)
- [remove-item](extensions-remove-item.md)
- [rename-item](extensions-rename-item.md)
- [restart](extensions-restart.md)
- [sysinit](extensions-sysinit.md)

## How extensions are loaded

- Extension files live in the extensions folder (`*:system:ScriptSmith:extensions:`).
- A file is treated as an extension only if its file type is **`$BC`** and
  its auxiliary type is **`$6502`** 
- When the NDA opens, Script Smith opens each extension file and loads its
  name and help resources, so every extension is listed in the Extensions
  menu and ready to use.
- An extension's code is loaded into memory only the first time the
  extension is actually used, and it is unloaded when the NDA window is
  closed. This lets an installed extension be ready to use without using up
  memory until a script calls it.
- Commands are dispatched by name, so the name an extension registers is what
  scripts type to run it.

## Passing arguments

Arguments are whitespace-separated, and each is passed to the extension as
text. A single argument that combines a variable or quoted string literal with
operators is evaluated inline before dispatch, so a path or name can be built
right on the command line:

```
copy-item -source $sourceDir+$fileName -destination :backup:
copy-item -source $sourceDir+"file.txt" -destination :backup:
rename-item -path :hd:+$fileName -name $newName
```

- `$a+$b` concatenates two variables (or adds two numbers).
- `$a+"text"` and `"text"+$a` concatenate a variable and a string literal.
- `$n+5` adds a numeric variable and a numeric literal.
- A bare word is not an operand, so `$a+suffix` is passed through unchanged.
- An argument with no variable or string literal (such as `2+3`) is also
  passed through unchanged. Quote an argument (`"..."`) to keep it literal.

## How an extension reports status

An extension communicates its outcome back to the running script. After a
command runs, Script Smith exposes four built-in variables that the script
can read to decide what to do next: `$success` (1 when the command succeeded,
0 when it failed), `$error` (16-bit error code; 0 on success, `$8000` and up
for extension errors, lower for GS/OS tool errors), `$result` (a
command-specific result value, such as a file type, size, or button number),
and `$resultString` (optional text result the command produced, empty when
there is none).

```
my-command -foo bar
if $success == 0
    log "my-command failed, error {0}" $error
fi
log "value {$resultString}"
```

This is the contract between an extension and a script: the extension reports
what happened, and the script decides how to respond.

---

To build one, see [Writing a Script Smith Extension](extensions-guide.md).
