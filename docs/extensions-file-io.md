# file-io

Low-level file reading and writing. Open files and read/write their contents one piece at a time, with full control over positioning and data format.

## Usage

```
file-io open (-path <path> | <path>) (-read | -write) [-overwrite | -append]
file-io read -ref <n> (-string [-length <bytes>] | -binary <variable> [-length <bytes>])
file-io write -ref <n> (-string <text> [-newline] | -binary $variable [-length <bytes>] | -newline)
file-io close -ref <n>
```

## Commands

### open

Open a file for reading or writing.

**Options:**
- `-path <path>` - File path. Can be a literal path or a variable; may be given as the final bare argument instead
- `-read` - Open for reading (mutually exclusive with `-write`)
- `-write` - Open for writing (mutually exclusive with `-read`)
- `-overwrite` - Truncate an existing file (write mode only)
- `-append` - Append to an existing file; position at end (write mode only)

**Result:**
- `$success` is `1` on success, `0` on failure
- `$result` contains the file reference number (a unique handle for this open file)

**Notes:**
- The file must already exist before opening (use `new-item` to create it first)
- Multiple files can be open simultaneously (up to 16)
- In validate mode, the path is checked but no file is opened (`$result` is `0`)
- Relative paths are expanded based on the current shell directory
- Path expressions (like `$dir + "file.txt"`) must be evaluated into a variable first before use with `-path`
- `-overwrite` and `-append` both require the file to exist

**Examples:**
```
declare string filepath :hd:data.txt
file-io open -path $filepath -read
$ref = $result

# For constructed paths:
declare string dir :hd:
declare string filename data.txt
$path = $dir + $filename
file-io open -path $path -write
```

### read

Read from an open file.

**Options:**
- `-ref <n>` - File reference number (required)
- `-string` - Read as text: one line or up to `-length` bytes (mutually exclusive with `-binary`)
- `-binary <variable>` - Read as binary data into a variable (mutually exclusive with `-string`)
- `-length <bytes>` - Maximum bytes to read (optional for string, optional for binary)

**Result:**
- `$success` is `1` on success, `0` on failure
- For `-string`: `$resultString` contains the text (without the line terminator). End of file sets `$result` = `1` with an empty `$resultString` (and `$success` = `1`); a blank line also yields an empty `$resultString` but leaves `$result` = `0`.
- For `-binary`: the data is stored in the specified variable; `$result` is the number of bytes read

**Notes:**
- String reads: `-length` specifies maximum bytes; without it, reads until line terminator (`\r` or `\n`)
- Binary reads: `-length` specifies exact bytes to read; without it, reads to end of file
- At end of file `$success` is `1` and `$result` is `1` (so a read loop can stop on `$result == 1`)
- In validate mode no file is read; `-ref 0` (the result of a validate-mode `open`) is accepted

**Examples:**
```
file-io read -ref $ref -string
$line = $resultString

file-io read -ref $ref -binary data -length 256
$bytesRead = $result
```

### write

Write to an open file.

**Options:**
- `-ref <n>` - File reference number (required)
- `-string <text>` - Write text (mutually exclusive with `-binary`); optional when `-newline` is given
- `-binary $variable` - Write binary data from a variable (mutually exclusive with `-string`)
- `-length <bytes>` - Number of bytes to write (optional for string; for binary, default is full variable size)
- `-newline` - Write a carriage return (`\r`). Used with `-string` it terminates the text; used alone (no `-string`) it writes only the newline

**Result:**
- `$success` is `1` on success, `0` on failure
- `$result` is the number of bytes written

**Notes:**
- Paths and variable values can be used as arguments; they are evaluated before passing to the extension
- `-newline` writes `\r`: after the text when combined with `-string`, or by itself to write only a newline (`file-io write -ref $ref -newline`)
- In validate mode nothing is written; `-ref 0` (the result of a validate-mode `open`) is accepted

**Examples:**
```
file-io write -ref $ref -string "Hello World" -newline
file-io write -ref $ref -binary $buffer -length 1024

# Write a blank line (newline only, no text)
file-io write -ref $ref -newline
```

### close

Close an open file.

**Options:**
- `-ref <n>` - File reference number (required)

**Result:**
- `$success` is `1` on success, `0` on failure

**Notes:**
- All open files are automatically closed when a script finishes
- Closing an invalid or already-closed ref fails gracefully
- In validate mode nothing is closed; `-ref 0` (the result of a validate-mode `open`) is accepted

**Examples:**
```
file-io close -ref $ref
```

## Common Patterns

### Read a text file line by line

```
file-io open -path :hd:log.txt -read
$ref = $result
while $success == 1
    file-io read -ref $ref -string
    if $success == 1
        log "Line: {0}" $resultString
    fi
done
file-io close -ref $ref
```

### Write a text file

```
file-io open -path :hd:output.txt -write
$ref = $result
if $success == 1
    file-io write -ref $ref -string "First line" -newline
    file-io write -ref $ref -string "Second line" -newline
    file-io close -ref $ref
fi
```

### Append to a file

```
file-io open -path :hd:log.txt -write -append
$ref = $result
if $success == 1
    file-io write -ref $ref -string "New entry" -newline
    file-io close -ref $ref
fi
```

## Error Handling

File I/O errors set `$success` to `0`, put the GS/OS error in `$error`, and log a message. Common issues:

- File not found: Check the path with `get-item`
- Too many open files: Close unused refs (maximum 16 concurrent)
- Path errors: Use `expand-path` to verify paths

Always check `$success` after operations:

```
file-io read -ref $ref -string
if $success == 0
    log "Read failed, error {0}" $error
else
    log "Read: {0}" $resultString
fi
```
