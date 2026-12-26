# change-item

Changes a file's ProDOS file type, auxiliary type, and/or access bits using
`GetFileInfoGS`/`SetFileInfoGS`.

## Usage

```
change-item [-filetype <hex|name>] [-auxtype <hex>] [-access <hex>]
            [-enable <name>] [-disable <name>] <path>
```

The path is the **final argument**; use `-path <path>` to put it elsewhere.

## Options

- `-filetype <hex|name>` - New file type. Accepts a hex value (`04` or `0x04`) or a name - see [File type names](#file-type-names). Do not use `$04`; `$` starts a variable reference.
- `-auxtype <hex>` - New auxiliary type (hex).
- `-access <hex>` - Set the whole access field (hex).
- `-enable <name>` - Set one access bit by name (see below). May be repeated.
- `-disable <name>` - Clear one access bit by name. May be repeated.
- `-path <path>` - Give the path explicitly (else it is the final argument).

At least one of `-filetype`, `-auxtype`, `-access`, `-enable`, or `-disable`
must be given.

## Access bit names

- `read` - `$0001`.
- `write` - `$0002`.
- `readwrite` - `$0003`.
- `invisible` - `$0004`.
- `backup` - `$0020`.
- `rename` - `$0040`.
- `destroy` - `$0080`.

## Examples

```
change-item -filetype 04 -auxtype 5445 -path :hd:file
change-item -filetype TXT :hd:file
change-item -filetype 06 -auxtype 2000 :hd:file
change-item -enable invisible :hd:file
change-item -disable destroy -enable rename :hd:file
```

## File type names

`-filetype` accepts these names (case-insensitive). Names that list an
auxiliary type also set it automatically.

- `TXT` - `$04`.
- `BIN` - `$06`.
- `SRC` - `$20`.
- `GWP` - `$50` / `$5445`.
- `ASM` - `$B0` / `$0003`.
- `PAS` - `$B0` / `$0005`.
- `CC` - `$B0` / `$0008`.
- `REZ` - `$B0` / `$0015`.
- `OBJ` - `$B1`.
- `LIB` - `$B2`.
- `S16` - `$B3`.
- `RTL` - `$B4`.
- `EXE` - `$B5`.
- `PIF` - `$B6`.
- `TIF` - `$B7`.
- `NDA` - `$B8`.
- `CDA` - `$B9`.
- `TOL` - `$BA`.
- `DVR` - `$BB`.
- `FEX` - `$BC` / `$0001`.
- `FST` - `$BD`.
- `FON` - `$C8`.
- `ICN` - `$CA`.
- `SND` - `$D8`.

## Behavior notes

- A named file type may also set the auxiliary type (e.g. `GWP` is
  `$50`/`$5445`, `CC` is `$B0`/`$0008`). You can still override the
  auxiliary type afterward with `-auxtype <hex>`.
- `-enable`/`-disable` modify what is already set (they read the current
  access via `GetFileInfoGS`), while `-access` replaces the whole field.
- HFS FST always reports the `read` bit as enabled, so `-disable read` has no
  visible effect on HFS volumes.
- The path is passed through `ExpandPathGS` first; a bad path (e.g. the
  `$0040` bad-path-syntax error) is reported.
- In validate (dry-run) mode the command validates the options and the path
  but does not write.

## Result

`success` is `1` on success, `0` on failure; `$error` holds the GS/OS error
code on failure. Check with `$success`/`$error`:

```
change-item -enable invisible :hd:file
if $success == 0
    log "change-item failed, error {0}" $error
fi
```