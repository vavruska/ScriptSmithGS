# remove-item

Removes a file, or a folder and (optionally) its contents, from the
filesystem.

## Usage

```
remove-item [options] <path>

```

The path is the **final argument**; use `-path <path>` to put it elsewhere.

## Options

- `-match <glob>` - Remove only items whose name matches. `path` must be a folder (the folder itself stays).
- `-recursive` - Requires a directory. With `-match`, descend into subfolders. Without `-match`, remove all files and folders under the directory, then the directory itself. Recursive removal implies `-hidden`.
- `-force` - Try to remove write-locked files by clearing access attributes; does not error if the path is not found.
- `-hidden` - Include invisible/hidden files/folders. This is implied by `-recursive`.
- `-path <path>` - Give the path explicitly (else it is the final argument).
- `-verbose` - Log the full path of each file removed.

## Examples

```
remove-item -force :harddrive:file.txt
remove-item :harddrive:sampledir            ; directory removed only if empty
remove-item -recursive :harddrive:sampledir ; removes the whole tree
remove-item -recursive -match *.SRC :harddrive:sampledir
remove-item -recursive -verbose :harddrive:sampledir
remove-item -match nomatch.* :harddrive:sampledir

```

## Behavior notes

- **File path** - deletes the file. Not found is an error unless `-force`. Using `-recursive` on a file is an error.
- **Directory, no options** - removed only if it is **empty**. If the destroy
  fails with `invalidAccess` while the directory has the `destroyEnable` bit,
  the error is reported as a non-empty directory, and the command returns
  `invalidAccess`.
- **Directory + `-recursive`** (no `-match`) - deletes everything inside
  (files and folders) and then the directory itself.
- **Directory + `-match`** - removes matching regular files; a matching folder
  is removed only if it becomes empty. The **top-level directory is never
  removed**. No matches is treated as **success**.
- `-match` wildcards: `*` matches any run of characters, `?` exactly one
  character, case-sensitive. `-match` with a file path is an error.
- Invisible items are skipped unless `-hidden`; recursive removal automatically includes them.

## Result

`success` is `1` on success, `0` on failure; `$error` holds the GS/OS error
code on failure (e.g. `invalidAccess`, `fileNotFound`). Check with `$success`/`$error`:

```
remove-item -recursive -path :fs:sampledir
if $success == 0
    log "remove failed, error {0}" $error
fi

```