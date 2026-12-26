# eol-convert

Converts a text file's line-ending convention.

## Usage

```
eol-convert <conversion> -source <file> [-destination <file>] [-force]
eol-convert <conversion> [-destination <file>] [-force] <file>
```

If `-source` is omitted, the final argument is used as the source file. A bare
source path must be the last argument and cannot be combined with `-source`.

If `-destination` is omitted, the source file is converted **in place**. If it
is given, the converted text is written there; an existing destination is only
replaced when `-force` is given. The source's file type and auxiliary type are
preserved (in place) or used for the new file.

## Conversions

- `lf2cr` - LF (Unix) to CR (Apple IIgs)
- `cr2lf` - CR to LF
- `lf2crlf` - LF to CRLF (Windows/DOS)
- `crlf2lf` - CRLF to LF
- `crlf2cr` - CRLF to CR
- `cr2crlf` - CR to CRLF
- `nl2lf` - mixed (CRLF, CR, LF) to LF
- `nl2crlf` - mixed to CRLF (existing CRLF is not doubled)
- `nl2cr` - mixed to CR
- `strip` - remove every CR and LF
- `strip-trailing` - remove one trailing line ending at EOF
- `ensure-lf` / `ensure-cr` / `ensure-crlf` - append the target line ending if
  the file does not end with one

The direct conversions (`lf2cr`, `cr2lf`, `lf2crlf`, `crlf2lf`, `crlf2cr`,
`cr2crlf`) assume the input uses the source convention. Use the `nl2*`
conversions to normalize files that contain mixed line endings.

## Options

- `-source <file>` - File to convert. If omitted, the final argument is used.
- `-destination <file>` - Output file. Omitted means convert in place.
- `-force` - Overwrite an existing destination.

## Result

- `$result` is the number of bytes in the converted file.
- `$success` is `1` on success, `0` on failure.
- On failure `$error` is set to `$8000` for an internal/argument error, or the GS/OS tool error code.

In validate (dry-run) mode the arguments and paths are checked but no file is
read or written.

## Examples

```
eol-convert lf2cr -source :hd:textfile
eol-convert lf2cr :hd:textfile
eol-convert cr2lf -source :hd:macfile -destination :hd:unixfile
eol-convert nl2crlf -source :hd:mixed -destination :hd:dosfile -force
eol-convert strip -source :hd:file
```
