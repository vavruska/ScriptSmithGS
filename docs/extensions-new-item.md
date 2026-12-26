# new-item

Creates a new empty regular file or a new directory.

## Usage

```
new-item [options] <path>

```

The path is the **final argument**; use `-path <path>` to put it elsewhere. A
missing path reports `path not specified`.

## Options

- `-directory` - Create the path as a directory (instead of a regular file).
- `-parent` - Also create any missing parent directories; also suppresses the "already exists" error.
- `-hidden` - Mark the created file/directory invisible.
- `-filetype <hex>` - ProDOS file type for a new regular file (`04` or `0x04`; `$04` is variable syntax).
- `-auxtype <hex>` - ProDOS auxiliary type for a new regular file (`0010` or `0x0010`; `$0010` is variable syntax).
- `-path <path>` - Give the path explicitly (else it is the final argument).

## Examples

```
new-item -directory :harddrive:newDir
new-item -parent -directory :harddrive:newDir1:newDir2
new-item -filetype 04 -auxtype 0010 :harddrive:newscript
new-item -filetype 04 -auxtype 0010 -path :harddrive:newscript

```

## Behavior notes

- **Without `-directory`** an empty regular file is created, using
  `-filetype` and `-auxtype` (hex values) for its ProDOS type.
- **With `-directory`** a directory is created.
- Creating a folder that already exists is an **error** ("directory already
  exists") unless `-parent` is given, in which case it is silently accepted.
- `-filetype`/`-auxtype` cannot be combined with `-directory`.

## Result

`success` is `1` when the item was created, `0` on failure; `$error` holds
the error code on failure. Check with `$success`/`$error`:

```
new-item -directory -path :fs:newFolder
if $success == 0
    log "create failed, error {0}" $error
fi

```