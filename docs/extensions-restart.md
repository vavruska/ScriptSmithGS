# restart

Restarts the Apple IIGS.

## Usage

```
restart [-force]
```

## Options

- `-force` - Restart immediately without asking for confirmation.

## Behavior notes

- With `-force`, the system restarts immediately.
- Without `-force`, a message box asks whether to restart. If the user
  cancels, the command reports failure (`success = 0`, `$error = $8008`), so
  `onerror stop` ends the script and `onerror continue` keeps it going.

## Result

`success` is `1` when the restart was issued, `0` when the user canceled the
confirmation or a bad argument was given; `result` is `1` in those failure
cases.
