# Script Smith

Script Smith is a script interpreter and automation tool for the Apple IIGS,
running as a New Desk Accessory (NDA) under GS/OS. It executes plain-text
scripts that use built-in commands and loadable extensions.

- Variables (`integer`, `longint`, `string`, `binary`) with scopes
- Expressions (arithmetic, comparisons, string concatenation)
- `if` / `else` / `fi` control flow
- Assignment with `$` prefix: `$count = $count + 1`
- Loadable extensions (file operations, dialog boxes, ...)
- `$success` / `$error` / `$result` built-ins reporting the last extension's outcome
- Built-in editor with validate mode and a log window

```
declare int total 0
declare string name "world"
$name = "hello " + $name
log "{0}" $name
if $total == 0
    log "nothing yet"
fi
```

## Building

*Full source code to be released at a later time (needs clearning up)*

Script Smith is written in C for ORCA/C and built with the GoldenGate
compatibility layer (`occ` / `iix`) by Kelvin Sherlock:

```
make
```

The `makefile` is set up for building on Linux; building on Windows or macOS
requires modifications. 

## Documentation

The documentation sources are in [`docs/`](docs/), starting with
[installation](docs/01-installation.md), [getting started](docs/02-getting-started.md),
and [your first script](docs/03-your-first-script.md), followed by the
[interactive shell](docs/05-the-interactive-shell.md),
[built-in commands](docs/06-built-in-commands.md),
[expression language](docs/07-the-expression-language.md), and
[script best practices](docs/08-script-best-practices.md). The reference
material includes the [extension overview](docs/extensions.md), the
[extension-writing guide](docs/extensions-guide.md), and the per-extension
docs.

## Testing

The test scripts in [`tests/scripts/`](tests/scripts/) create and remove files
while they run. They currently use the scratch location `:sctest:`; the nufx
test uses `:sctest:nufxTest:`. Before running them, edit the `topLevel`
declaration at the top of each script to a writable scratch folder or
partition on your system. Do not point them at a folder containing data you
want to keep.
