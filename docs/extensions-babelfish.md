# babelfish

Queries and drives the Babelfish translation system: it can list the
translators available for a data kind or translate one file to another.

The first argument is the subcommand, `convert` or `info`. The Babelfish NDA
must be installed and enabled, or every command reports
`Babelfish not detected`.

## Usage

```
babelfish convert -inputFile <file> -outputFile <file>
                  -importTranslator <n> -exportTranslator <n>
                  -type <type> [-force] [-verbose]
babelfish info -type <type> (-import | -export)
               (-getid <id> | -list) [-verbose]
```

## `-type` values

`text`, `graphic-pixel`, `graphic-color`, `graphic-quickdraw`, `font`,
`sound`, `animation`, `publishing`.

## `convert`

Translates `-inputFile` to `-outputFile` using `-importTranslator` to read and
`-exportTranslator` to write. All four options are required, as is `-type`.

- `-inputFile <file>` - File to translate. Required.
- `-outputFile <file>` - File to write. Required.
- `-importTranslator <n>` - Translator used to read the input (an integer id). Required.
- `-exportTranslator <n>` - Translator used to write the output (an integer id). Required.
- `-type <type>` - The data kind. Required.
- `-force` - Optional; currently accepted but unused by the (unimplemented) conversion.
- `-verbose` - Log the conversion summary and the resolved input/output paths.

The conversion itself is not implemented yet; the arguments are parsed and
validated, and the translators are checked against the data kind. In
validate (dry-run) mode only the arguments are checked.

## `info`

Lists translators, or looks up a translator id by name.

- `-type <type>` - The data kind. Required.
- `-import` / `-export` - Which direction to query. Exactly one is required.
- `-list` - List the translators for the type and direction.
- `-getid <name>` - Return the id of the translator whose name matches (by prefix).
- `-verbose` - With `-getid`, log each translator examined and the match found
  (or a "no match" message).

Exactly one of `-list` or `-getid` may be given. If neither is given, the last
argument is used as the `-getid` value. `-import` and `-export` are mutually
exclusive, as are `-getid` and `-list`.

## Examples

```
babelfish info -type text -import -list
babelfish info -type sound -export -getid WAVE
babelfish info -type text -import Sound
babelfish convert -inputFile :hd:in -outputFile :hd:out -importTranslator 1 -exportTranslator 2 -type text
```

## Result

For `info -list`, `success = 1` and the translators are written to the log.
For `info -getid`, `success = 1` and `result` holds the translator id (or
`success = 0` and `$error = $8005` when no translator matched). For `convert`,
`success` reflects the conversion outcome.
