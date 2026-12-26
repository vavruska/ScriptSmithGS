# The Expression Language

Expressions combine literals, variables, and operators. They are used in
assignments, `if` conditions, `while` and `do` conditions, and as arguments to
extension commands.

## Where Expressions Appear

```
set total $count * 2
$count = $count + 1

if $count > 0
    log "Count is positive"
fi

log "Total: {0}" $total
copy-item -source $source -destination $dest + ".bak"
```

In an argument, a compact expression such as `$source + ".bak"` is evaluated
before the command receives it. A quoted string remains a string literal; a
plain word remains a plain argument.

## Precedence

Expressions are evaluated with parentheses first, then `*` and `/`, then `+`
and `-`, and comparisons last (`==`, `!=`, `<`, `>`, `<=`, `>=`, `in`, `!in`).
`*` and `/` bind more tightly than `+` and `-`.

```
set x 2 + 3 * 4
set y (2 + 3) * 4
```

The results are `14` and `20`.

Parentheses can also make intent clearer:

```
set total ($hours * $rate) + $bonus
```

## Operators

### Arithmetic

The arithmetic operators are `+` (add two numbers; concatenate if either
operand is a string), `-` (subtract), `*` (multiply), and `/` (integer
divide).

```
set a 10 + 5
set b 10 - 3
set c 4 * 3
set d 20 / 4
```

There is no unary minus. Use subtraction from zero for a negative value:

```
set temperature 0 - 15
```

Division truncates toward zero. Division by zero is an expression error.

### Comparisons

The comparison operators are `==` (equal), `!=` (not equal), `<` (less than),
`>` (greater than), `<=` (less than or equal), `>=` (greater than or equal),
`in` (position of left text in right text), and `!in` (1 when left text is
absent from right text).

Comparisons return `1` for true and `0` for false.

For `==` and `!=`, both operands are compared as text. This means `1 == "1"` is
true. For `<`, `>`, `<=`, and `>=`, both operands must be numeric.

```
if $count == 0
    log "Nothing to do"
fi

if $status != "ready"
    log "Not ready"
fi

if $count > 10
    log "Too many"
fi
```

There are no `&&`, `||`, or `not` operators. Use nested or separate `if`
statements:

```
if $age >= 18
    if $age <= 65
        log "Working age"
    fi
fi
```

### Substring Tests

The `in` operator searches for the left operand inside the right operand. It
returns the one-based position of the first match, or `0` when there is no
match. The `!in` operator returns `1` when the left operand is absent and `0`
when it is present.

Both operands are treated as text.

```
declare integer pos

set pos "apple" in "pineapple"
if $pos > 0
    log "Found at position {0}" $pos
fi

if "admin" !in $username
    log "Not an administrator"
fi
```

## Literals

### Numbers

Integer literals are decimal by default:

```
set count 42
set count 0
```

Hexadecimal literals use the `0x` prefix:

```
set mask 0xFF
if $error == 0x8001
    log "Extension argument error"
fi
```

Bare hexadecimal is not accepted in expressions. `8001` is decimal; use
`0x8001` for hexadecimal.

There is no unary minus. Use `0 - value` when a negative value is needed:

```
set temperature 0 - 15
```

### Strings

String literals are enclosed in double quotes:

```
set greeting "Hello, World"
set path ":hd:data:file.txt"
```

Inside a quoted string, a backslash escapes the next character. Supported
escapes include:

- `\"`
- `\'`
- `\\`
- `\r`
- `\n`
- `\t`
- `\b`
- `\f`
- `\a`

Examples:

```
log "She said \"hello\""
log "line one\r\nline two"
```

A quoted string with no closing quote is a syntax error and stops the script.

## Variables

Use `$` followed by the variable name to read a value:

```
set total $a + $b
set message "Value: " + $value
log "total={0}" $total
```

Variable names can be up to 14 characters. They begin with a letter and contain
only letters and digits.

Numeric variables are read as numbers. String variables are read as text. If a
string contains digits, it is still a string for arithmetic purposes.

The special variables `$success`, `$error`, `$result`, and `$resultString` can
be used anywhere a variable is used. They cannot be shadowed by user
declarations.

## String Concatenation

The `+` operator performs arithmetic when both operands are numeric. If either
operand is a string, it concatenates the two values as text.

```
set path ":hd:data:" + "file.txt"
set label "Count: " + $count
```

Results:

```
:hd:data:file.txt
Count: 7
```

A number is converted to decimal text when concatenated with a string. This is
useful for building filenames and paths:

```
declare string folder ":sctest:"
declare integer index 1
set filename $folder + "file" + $index + ".txt"
```

## Truthiness

In `if`, `while`, and `do` conditions, a non-empty value other than `"0"` is
true; an empty value is false, and so is the text `"0"`. Comparisons return
`1` or `0`, so they map naturally to true and false.

```
if $success
    log "Succeeded"
fi

if $error == 0
    log "No error"
fi
```

The two checks are not equivalent. `$success` is `0` for a failed command, but a
negative check such as `get-item -exists` can also set `$success` to `0` without
setting `$error`.

## Expressions in Contexts

### Assignment

```
declare integer count 0
set count $count + 1
```

or:

```
$count = $count + 1
```

Both forms evaluate the right-hand side and store the result in the variable
named on the left.

### if Conditions

```
if $count > 10
    log "Many"
else
    log "Few"
fi
```

The expression is evaluated first. If it is true, the `if` branch runs;
otherwise, the `else` branch runs when present.

### Loop Conditions

```
while $count < 10
    set count $count + 1
done
```

The condition is re-evaluated at the start of each `while` pass. In a `do`
loop, it is re-evaluated at the end.

### Inline Command Arguments

```
copy-item -source $source -destination $dest + ".bak"
```

The destination expression is evaluated before `copy-item` runs. Spaces around
operators are optional:

```
set result $a+$b
set result $a + $b
set result ($a + $b) * $c
```

## Type Behavior

Expressions use 32-bit signed arithmetic internally.

- Numeric + numeric — Arithmetic
- String + anything — Concatenation
- Numeric - numeric — Arithmetic
- String with `-`, `*`, `/` — Error
- `==`, `!=` — Text comparison
- `<`, `>`, `<=`, `>=` — Numeric comparison only
- `in`, `!in` — Text search

A string variable containing `"123"` is not automatically converted to a number
for arithmetic. Use an integer or longint variable for numeric values.

## Error Handling

An expression error skips the statement that contains it. It is not an extension
error, so `onerror stop` and `onerror continue` do not apply to the expression
itself. If the expression is an argument to an extension command, the command may
fail or be skipped, and the normal extension error handling applies.

Errors include division by zero, arithmetic on a string, a missing variable, a
missing or extra operand, mismatched parentheses, an invalid comparison operand,
and a result too large for the expression region.

```
set x 10 / 0
log "This line is not reached when onerror stop is active"
```

With the default `onerror stop`, an extension command whose argument expression
fails can stop the script. Built-in assignment errors are logged; control-flow
errors can stop the script structurally.

## Useful Patterns

### Build a path

```
declare string folder ":hd:data:"
declare string name "report.txt"
declare string path
set path $folder + $name
```

### Count

```
declare integer count 0
$count = $count + 1
```

### Accumulate

```
declare integer total 0
declare integer count 1

while $count <= 10
    set total $total + $count
    set count $count + 1
done

log "Sum: {0}" $total
```

### Check a result

```
get-item -exists :hd:myfile
if $success == 1
    log "File exists"
else
    log "File is missing"
fi
```

### Test a substring

```
declare integer pos
set pos ".txt" in $filename

if $pos > 0
    log "Text file"
fi
```

## Tips

- Use parentheses when precedence is not obvious.
- Quote string literals; a bare word is not an expression operand.
- Use `0 - value` instead of unary minus.
- Use integer or longint variables for arithmetic.
- Test complicated expressions in the shell with `log`.
- Avoid very long inline expressions; use intermediate variables.

## Next Steps

- [Built-in Commands](06-built-in-commands.md) — assignment, conditions, and
  loops.
- [Script Best Practices](08-script-best-practices.md) — robust patterns and
  style.
