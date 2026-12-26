# nufx

Creates, lists, extracts, and updates NuFX (ShrinkIt) archives.

This extension uses NuLib2 and NufxLib by Andy Fadden
(https://github.com/fadden/nulib2).

## Usage

```
nufx add [options] [-archive <file>] [-root <dir>] (-path <file> | <file>)...
nufx extract [options] [-archive <file>] [-destination <dir>] [<file>...]
nufx list [options] [-archive <file>] [<file>...]
nufx fulllist [options] [-archive <file>] [<file>...]
nufx test [options] [-archive <file>] [<file>...]
nufx delete [options] [-archive <file>] (-path <file> | <file>)...
```

`-archive` names the archive to operate on. If it is omitted, the first bare
argument is used as the archive and all following bare arguments are files.
All options must come before the bare arguments.

## Commands

- `add` - Add files, creating the archive if needed.
- `extract` - Extract files.
- `list` - List archive contents as file names only.
- `fulllist` - List archive contents with the full formatted listing.
- `test` - Test archive integrity.
- `delete` - Delete files from the archive.

## Options

- `-archive <file>` - Archive file. If omitted, the first bare argument is used.
- `-path <file>` - File to add, extract, or delete. May be repeated; bare file
  arguments are also accepted.
- `-destination <dir>` - Extract into this directory. It is created if missing; its
  parent directory must already exist. Extract only. Any unambiguous prefix is accepted, such as `-dest`, `-des`, `-de`, or `-destin`.
- `-root <dir>` - Archive root. The file paths must include this root; only
  the part after it is stored. Add only. Ignored when `-junk` is used.
- `-update` - Add: update existing files.
- `-freshen` - Add: update existing files only.
- `-recursive` - Recurse into subdirectories.
- `-hidden` - Include invisible files when adding. Hidden files are skipped by default.
- `-junk` - Do not store directory names.
- `-nocompress` - Store files without compression.
- `-comments` - Add one-line comments.
- `-force` - Overwrite existing files. `-stomp` and `-overwrite` are aliases.
- `-verbose` - Enable engine progress/status output.

Options are case-insensitive and matched by prefix. Because of that, spell out
`-freshen` versus `-force` when the prefix would be ambiguous.

## Examples

```
nufx add -update -archive :hd:archive.shk -path :hd:file
nufx add -archive :hd:archive.shk -path :hd:file1 -path :hd:file2 -recursive -junk -nocompress -force
nufx add :hd:archive.shk :hd:file1 :hd:file2
nufx list -archive :hd:archive.shk
nufx list :hd:archive.shk
nufx fulllist -archive :hd:archive.shk
nufx add -archive :hd:archive.shk -root :hd: -recursive :hd:release
nufx extract -archive :hd:archive.shk -destination :hd:output -path file
nufx extract :hd:archive.shk file
nufx delete -archive :hd:archive.shk -path file
nufx delete :hd:archive.shk file
nufx test -archive :hd:archive.shk
```

## Result

- `$success` is 1 when the engine reports success, 0 otherwise.
- `$error` is 0 on success. On failure it is `$8000` for an argument error,
  the GS/OS loader error code for a load failure, or `$8007` for an error
  reported by the NuFX engine.
- `$result` is 0; nufx does not return a numeric command result.
- The command's output is written to the Script Smith log and returned in
  `$resultString`.

## Validate

In validate (dry-run) mode the command is parsed and checked, but the engine
does not open or modify the archive.

## Notes

- Deleting the last file from an archive removes the archive itself.
- If `-archive` is omitted, the first bare argument is the archive and the
  remaining bare arguments are files. All options must come first.
- Error messages are always shown; `-verbose` adds status/progress output.
- Hidden files are skipped during add unless `-hidden` is specified.
- Raw Binary II archives (`.BNY`/`.BQY`) are not supported. NuFX files wrapped in Binary II (`.BXY`/`.BSE`) are still readable.
- `-root <dir>` - Add: treat this directory as the archive root. The file
  paths must include the root; the stored names have the root removed.
- New archives are created with file type `$E0` and aux type `$8002`.
- Use `-force` with `add` or `extract` to overwrite existing files without
  prompting.
- `extract` extracts to the current prefix unless `-destination` is given. Stored
  subdirectories are created under the destination. Use `-junk` when adding to
  store only the file name.
