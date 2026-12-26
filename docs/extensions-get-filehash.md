# get-filehash

Computes a checksum of a file and returns it as lower-case hex text.

## Usage

```
get-filehash [-algorithm <name>] [-path <path>] <path>
```

The path is the final argument unless `-path` is given. The file's data and
resource forks are both hashed, in that order, and the digest is returned in
`$resultString`.

## Options

- `-algorithm <name>` - Hash algorithm: `md5` (the default), `sha1`, `md2`, or `md4`. An unknown name is an error.
- `-path <path>` - Give the path explicitly, so it need not be the final argument.

Option names match case-insensitively and by prefix, so `-a` and `-algo` work
for `-algorithm`, and `-p` works for `-path`.

## Examples

```
get-filehash :hd:file
get-filehash -algorithm sha1 :hd:file
get-filehash -a md5 -p :hd:file
```

## Behavior notes

- Both the data fork and the resource fork are hashed (data first, then
  resource). An empty file therefore hashes to the well-known digest of the
  empty input for the chosen algorithm.
- The hash is produced by the Hash Tool (tool `$0080`). If it cannot be
  loaded, the command fails with `Hash Tool ($0080) not present`.
- In validate (dry-run) mode the path and arguments are checked but no hash
  is computed.

## Result

On success `success = 1`, `result = 0`, and `$resultString` holds the
lower-case hex digest (32 hex digits for md5/md2/md4, 40 for sha1). On failure
`success = 0` and `$error` holds the GS/OS error code (below `$8000`) or an
extension error code (`$8000` and up).
