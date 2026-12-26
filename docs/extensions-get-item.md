# get-item

Reads a single field from a file's ProDOS `FileInfo` record (via
`GetFileInfoGS`) and returns it to the script through `$result` and
`$resultString`. It can also assert properties of the file.

## Usage

```
get-item <field> [<check>...] [-path <path>] <path>
```

The path is the **final argument**; use `-path <path>` to put it elsewhere.
Usually you pass the field first:

```
get-item -fileType :hd:file
```

A field is optional if you give at least one check (see [Checks](#checks)).

## Fields

- `-access` - Access bits.
- `-fileType` - File type.
- `-auxType` - Auxiliary type (32-bit).
- `-storageType` - Storage type.
- `-createDateTime` - Creation date/time.
- `-modDateTime` - Modification date/time.
- `-eof` - Logical end-of-file (32-bit).
- `-blocksUsed` - Blocks used (32-bit).
- `-resourceEOF` - Resource fork end-of-file (32-bit).
- `-resourceBlocks` - Resource fork blocks used (32-bit).

Field names are the `FileInfo` structure member names (camel case).

## Checks

These are optional assertions about the file. If **any** check does not match,
`success` is `0` (but the field value, if a field was requested, is still
returned in `$result`).

- `-isFiletype <hex>` - The file type equals `<hex>` (accepts `0x04` or `04`; do not use `$04`, which starts a variable reference).
- `-isAuxType <hex>` - The 32-bit auxiliary type equals `<hex>` (`0xDEAD` or `DEAD`).
- `-isRead` - The `read` bit (`$0001`) is set.
- `-isWrite` - The `write` bit (`$0002`) is set.
- `-isReadWrite` - The `read` and `write` bits (`$0003`) are set.
- `-isInvisible` - The `invisible` bit (`$0004`) is set.
- `-isBackup` - The `backup-needed` bit (`$0020`) is set.
- `-isRename` - The `rename-enable` bit (`$0040`) is set.
- `-isDelete` - The `delete`/`destroy-enable` bit (`$0080`) is set (alias `-isDestroy`).
- `-exists` - The file must exist. This is a presence check, not an access
  check: a missing file sets `success` to `0`, with `$error` and `$result`
  staying `0`. This does not trigger `onerror stop`; test `$success` to skip
  work when the file is absent.

Access checks may be combined and repeated; every one given must pass:

```
get-item -isRead -isWrite -isBackup :hd:file
```

## Results

- The field's value is written to `$result`.
- The **32-bit** fields (`-auxType`, `-eof`, `-blocksUsed`, `-resourceEOF`,
  `-resourceBlocks`) return their full value in `$result`.
- The date/time fields (`-createDateTime`, `-modDateTime`) return a formatted
  `YYYY-MM-DD HH:MM:SS` string in `$resultString` (with `$result` = `0`).
- Checks set `success` to `1` when they all match, `0` otherwise.
- On failure `success` is `0`; `$error` holds the error code (`$8000` and up for extension errors, GS/OS error below that)
  (e.g. `$0046` for "file not found"), except for `-exists` on a missing file,
  where `$error` and `$result` stay `0`.

## Examples

```
get-item -fileType :hd:file
if $result == 0x04
    log "it's a text file"
fi

get-item -isFiletype 0x04 -isRead -isBackup :hd:file
if $success == 0
    log "not a readable, backed-up text file"
fi

get-item -exists :hd:file
if $success == 0
    log "file is missing"
fi

get-item -eof :hd:file
log "size is {$resultString} bytes"

get-item -modDateTime :hd:file
log "last modified {$resultString}"
```

## Behavior notes

- The path is passed through `ExpandPathGS` first; a bad path (e.g. the
  `$0040` bad-path-syntax error) is reported.
- `get-item` is read-only, so it also works in validate (dry-run) mode.

