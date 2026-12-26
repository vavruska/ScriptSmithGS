# copy-item

Copies a file or an entire folder (optionally filtering by name) between
GS/OS paths.

## Usage

```
copy-item [options] -source <path> -destination <path>
copy-item [options] <source path> <destination path>

```

## Options

- `-source <path>` - File or folder to copy. Optional if a positional path is
  given.
- `-destination <path>` - Where to put it: a full target file path, or a
  folder. Optional if a positional path is given.
- `-recursive` - Copy a folder and its nested folders.
- `-match <glob>` - Copy only items whose name matches the glob. `-source` must be a folder.
- `-force` - Replace an existing destination file; also allows creating a missing destination folder.
- `-hidden` - Include invisible/hidden files.
- `-verbose` - Log each file copied.

## Examples

```
copy-item -source :sysDisk:samplefile.txt -destination :dataDisk:
copy-item -source :sysDisk:samplefile.txt -destination :dataDisk:newfile.txt
copy-item :sysDisk:samplefile.txt :dataDisk:newfile.txt
copy-item -recursive -source :sysDisk:sampledir -destination :dataDisk:
copy-item -recursive -hidden -match *.SRC -source :sysDisk:sampledir -destination :dataDisk:

```

## Behavior notes

- Bare args fill whichever of `-source` / `-destination` is missing: two bare
  paths are source then destination; a single bare path fills the missing one
  when the other flag is used.
- **File source** - copies the file to the destination (a new file path, or
  into a folder).
- **Folder source** - copies the whole tree; use `-recursive` for nested
  folders.
- Existing destination files are **not** overwritten unless `-force` is given.
- A missing destination folder is created with `-force` (or automatically
  during recursive descent).
- `-match` wildcards: `*` matches any run of characters (including none),
  `?` matches exactly one character. Matching is **case-sensitive**.
- `-match` with a file source is an error.

## Result

`success` is `1` when the copy completed, `0` on failure; `$error` holds the
GS/OS error code when it failed. The script can check these with `$success`
and `$error`.