# rename-item

Renames a file or folder on the **same volume**.

## Usage

```
rename-item -source <path> -destination <path> [-force] [-hidden]
rename-item <source path> <destination path> [-force] [-hidden]

```

## Options

- `-source <path>` - File or folder to rename. Optional if the positional
  arguments are used.
- `-destination <path>` - New name or path. Optional if the positional
  arguments are used.
- `-force` - If the destination already exists, remove it first.
- `-hidden` - Make the renamed item invisible.

When `-source` and `-destination` are both omitted, the two bare paths are the
source and destination, in that order. A single bare path fills whichever flag
is missing (e.g. `-source src newname`).

## Examples

```
rename-item -source :hd:file1 -destination :hd:file2
rename-item -source :hd:file1 -destination file2
rename-item -source :hd:sub1:file1 -destination sub2:file1
rename-item :hd:file1 :hd:file2

```

## Resolving the destination

- A destination that begins with `:` is taken as a **full path**.
- A destination without a leading `:` is **relative to the source's volume**:
  the source's volume prefix is prefixed to it. So
  `-source ":hd:sub1:file1" -destination "sub2:file1"` renames `file1` to
  `:hd:sub2:file1`, and `-destination file2` becomes `:hd:file2`.

## Same volume requirement

The destination **must be on the same volume** as the source. If the
destination's volume differs (e.g. `:hd:` -> `:newdrive:`), the command fails
with `source and destination must be on the same volume`. Same-volume moves
across directories are allowed (`:hd:sub1:file1` -> `:hd:sub2:file1`).

## Behavior notes

- If the destination already exists:
  - with `-force` it is removed first (failed removal is an error);
  - without `-force`, the command fails with `destination ... already exists`.
- Works on both files and folders.

## Result

`success` is `1` on success, `0` on failure; `$error` holds the GS/OS error
code on failure. Check with `$success`/`$error`:

```
rename-item -source :hd:file1 -destination file2
if $success == 0
    log "rename failed, error {0}" $error
fi

```