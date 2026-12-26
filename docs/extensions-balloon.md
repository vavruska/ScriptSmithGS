# balloon

Creates and edits ShrinkIt (NuFX) archives through the Balloon NDA.

Balloon keeps one archive open at a time. `open` and `add -create` open an
archive, and `close` closes it. The Balloon NDA must be installed and enabled,
or every command reports `Balloon not active`.

## Usage

```
balloon open <path>
balloon add [-create <path>] [-force] [-recursive] [-hidden] [-parent]
            [-match <pattern>] [-path <filepath>] [-verbose] [filepath]
balloon close
```

## Commands

- `open <path>` - Open an existing archive. Fails if an archive is already open, if the path is missing, or if it is a directory.
- `add [flags] [filepath]` - Add a file (or, with `-recursive`, a folder) to the open archive. With `-create` it first creates a new archive.
- `close` - Close the open archive. Fails if nothing is open.

## `add` options

- `-create <path>` - Create a new archive at `path` first, then add to it. Fails if an archive is already open.
- `-force` - With `-create`, replace an existing archive of the same name.
- `-recursive` - Include a folder's subdirectories.
- `-hidden` - Include invisible files.
- `-parent` - Keep the parent folder's name in the stored path (for a folder source).
- `-match <pattern>` - Add only entries whose name matches the case-insensitive wildcard pattern (`*` and `?`).
- `-path <filepath>` - Give the file path explicitly, so it need not be the final argument.
- `-verbose` - Log each file added.

Without `-path`, the last non-option argument is the path. Options may appear
in any order and match case-insensitively by prefix. Note that `-path` and
`-parent` both start with `-p`, so a bare `-p` selects `-path` (it is checked
first); spell out `-par` or more for `-parent`.

## Examples

```
balloon open :hd:archive.shk
balloon add -recursive :hd:folder
balloon close

balloon add -create :hd:new.shk -force -verbose :hd:file
```

## Behavior notes

- `add -create` opens the new archive, so a later `add` or `close` operates on
  it.
- The "one archive open at a time" rule means `open` and `add -create` fail
  while an archive is open, and `add`/`close` fail while none is open.

## Result

`success` is `1` when the command completed, `0` on failure; `$error` is
`$8000` for a bad argument or `$8007` for an archive error reported by Balloon.
