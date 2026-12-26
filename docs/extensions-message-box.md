# message-box

Draws an alert window on the desktop with a message, up to three buttons, and
an optional icon.

## Usage

```
message-box [options] <message>
```

The message is the final argument that does not start with `-` (usually
quoted, so it may contain spaces). Option names are matched case-insensitively
by prefix (so `-b` and `-but` select `-button`); icon names are matched
case-insensitively.

## Options

- `-icon <name>` - Icon shown in the window: `none`, `stop`, `note`, `caution`, `disk`, `swap`. Unknown icons are an error.
- `-button <name>` - Add a button (up to 3). The first button is `Ok` by default. A fourth button is an error.
- `-default <n>` - Default button by position (`1`..`3`). Out of range is an error.
- `-size <n>` - Window size (`1`..`9`). `0`, or omitting the option, auto-sizes from the message length. `>9` is an error.
- `-separator <c>` - Change the separator character used to build the alert (default `/`). Change it if your message contains a `/`.

## Examples

```
message-box -icon caution -button Cancel -button Continue -default 1 -size 4 "Cancel or Continue"
```

## Behavior notes

- The message is whatever non-option argument remains.
- With no buttons, a single Ok button is shown.
- Errors (bad icon/button/default/size, unknown option) are reported to the
  log.

## Result

On success (`success = 1`) the alert is shown and `result` holds the **button
pressed as a zero-based index** (`0` = first button ... `2` = third). On a parse
error `success = 0` and `$error = $8001`.

```
message-box -button Yes -button No "Continue?"
if $result == 0
    log "chose Yes"
else
    log "chose No"
fi
```