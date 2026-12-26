# cadius

Creates and manages ProDOS disk images (2MG, HDV, and PO). It can catalog,
check, extract, add, rename, move, delete, and create volumes.

This extension is a port of the Cadius 1.1 application by Brutal Deluxe
Software (Olivier Zardini). More information about Cadius can be found at
https://www.brutaldeluxe.fr/products/crossdevtools/cadius/index.html.

## Usage

```
cadius catalog        -image <image> [-verbose]
cadius check-volume   -image <image> [-verbose]
cadius extract-file   -image <image> -path <prodos_file>   -destination <dir> [-verbose]
cadius extract-folder -image <image> -path <prodos_folder> -destination <dir> [-verbose]
cadius extract-volume -image <image> -destination <dir> [-verbose]
cadius rename-file    -image <image> -path <prodos_file>   -name <new_name> [-verbose]
cadius rename-folder  -image <image> -path <prodos_folder> -name <new_name> [-verbose]
cadius rename-volume  -image <image> -name <new_volume> [-verbose]
cadius move-file      -image <image> -path <prodos_file>   -destination <folder> [-verbose]
cadius move-folder    -image <image> -path <prodos_folder> -destination <folder> [-verbose]
cadius delete-file    -image <image> -path <prodos_file> [-verbose]
cadius delete-folder  -image <image> -path <prodos_folder> [-verbose]
cadius delete-volume  -image <image> [-verbose]
cadius add-file       -image <image> -destination <prodos_folder> -source <file> [-verbose]
cadius add-folder     -image <image> -destination <prodos_folder> -source <folder> [-verbose]
cadius create-folder  -image <image> -path <prodos_folder> [-verbose]
cadius create-volume  -image <image> -name <volume_name> -size <size> [-verbose]
```

Commands and option names are case-insensitive and may be abbreviated to any
unique prefix. Hyphens in command names are optional (`extract-file` and
`extractfile` are the same command). Bare arguments fill missing options in
the order shown above, so the original Cadius positional syntax also works:

```
cadius catalog :hd:disk.po
cadius extract-file :hd:disk.po /MYVOL/FILE :hd:output
```

Images use the filename extension to select the format: `.2MG`, `.HDV`, or
`.PO`. ProDOS paths inside the image accept `/` or `:` separators, for example
`/MYVOL/FOLDER/FILE` or `:MYVOL:FOLDER:FILE`. Host paths and output folders use
normal GS/OS syntax and resolve against the current prefix; slash-style host
paths such as `/sctest/disk.2mg` are expanded with GS/OS `ExpandPathGS` to
`:sctest:disk.2mg`.

## Commands

- `catalog` - List the files, folders, dates, types, and block usage of an
  image.
- `check-volume` - Check the volume bitmap and report blocks claimed twice or
  not marked correctly.
- `extract-file` - Extract one file from the image to a GS/OS folder.
- `extract-folder` - Extract a folder and its contents recursively.
- `extract-volume` - Extract the entire volume recursively.
- `rename-file`, `rename-folder`, `rename-volume` - Rename an entry in the
  image.
- `move-file`, `move-folder` - Move an entry to another folder in the image.
- `delete-file`, `delete-folder`, `delete-volume` - Delete an entry or erase
  the volume contents.
- `add-file`, `add-folder` - Add a GS/OS file or folder tree to a folder in
  the image.
- `create-folder` - Create a new folder in the image.
- `create-volume` - Create a new image. The size is in KB or MB, such as
  `800`, `800KB`, or `32MB`; the range is 144KB to 32MB.

## Options

- `-image <image>` - Disk image file.
- `-path <path>` - ProDOS path inside the image (`/` or `:` separators).
- `-destination <path>` - Output folder for extract commands, target folder
  for move commands, or target ProDOS folder for add commands.
- `-source <path>` - Host file or folder to add.
- `-name <name>` - New file, folder, or volume name for rename commands, or
  the volume name for `create-volume`.
- `-size <size>` - New volume size for `create-volume`, in KB or MB.
- `-verbose` - Enable status output.

## Examples

```
cadius catalog -image :hd:disk.po
cadius check-volume -image :hd:disk.po
cadius create-volume -image :hd:new.2mg -name MYVOL -size 32MB
cadius create-folder -image :hd:disk.po -path /MYVOL/DOCS
cadius add-file -image :hd:disk.po -destination /MYVOL/DOCS -source :hd:readme.txt
cadius add-folder -image :hd:disk.po -destination /MYVOL -source :hd:release
cadius extract-file -image :hd:disk.po -path /MYVOL/DOCS/readme.txt -destination :hd:out
cadius extract-folder -image :hd:disk.po -path /MYVOL/DOCS -destination :hd:out
cadius rename-file -image :hd:disk.po -path /MYVOL/DOCS/readme.txt -name notes.txt
cadius move-file -image :hd:disk.po -path /MYVOL/DOCS/notes.txt -destination /MYVOL
cadius delete-file -image :hd:disk.po -path /MYVOL/notes.txt
```

## Result

- `$success` is 1 when the command completed without a reported error, 0 when
  an error was reported or the image could not be loaded.
- `$error` is 0 on success. On failure it is `$8000` for an argument error,
  the GS/OS loader error code for a load failure, or `$8007` for an error
  reported by the Cadius engine.
- `$result` is 0; cadius does not return a numeric command result.
- The command's output is written to the Script Smith log and returned in
  `$resultString`.

## Validate

In validate (dry-run) mode the command and arguments are validated, but the
engine does not open or modify the image. Check-volume and catalog also skip
reading the image in validate mode.

## Notes

- Added files preserve their GS/OS file type, aux type, access bits, dates,
  and resource fork.
- Extracted files are created with the stored file type, aux type, access
  bits, dates, and resource fork.
- Extracted files and temp files are written next to the target image; the
  image is modified only when the command succeeds in updating it.
- `-size` accepts a plain KB number (`800`), a `KB` suffix (`800KB`), or an
  `MB` suffix (`16MB`). Volume sizes range from 144KB to 32MB.
- The `-verbose` flag adds status lines; error messages are always shown.
