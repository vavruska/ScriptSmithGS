# The Editor

The editor is where you create and modify scripts. You start it from the main
Script Smith window with **New**, **Open**, or **Edit**.

- **New** creates a script in the normal scripts folder.
- **Open** is a main-window button that selects a script from any folder.
- **Edit** opens the script selected in the script list.

The editor's File menu does not have an Open command. Use the main window's
**Open** button to open an existing script, or use **File → Import** to insert
the contents of a text file into the current script.

## The Editing Window

The editor is a text window with its own menu bar. The window title shows
`Edit:` followed by the script name.

The editor tracks whether the text has changed. If you close with unsaved
changes, Script Smith asks whether to save them first. **Validate** and
**Execute** require all changes to be saved before they run.

Use **File → Validate** before **File → Execute**. Validate checks the script
without running it or modifying files.

## File Menu

- **Save** (`OA-S`) — Saves the current script.
- **Save As** — Saves the script under a new name.
- **Option-Save As** — Saves the script anywhere on the system using the Standard File Put dialog.
- **Revert** — Discards changes and reloads the last saved version after confirmation.
- **Import** (`OA-I`) — Inserts the contents of a text file at the current position.
- **Close** (`OA-W`) — Closes the editor, prompting to save unsaved changes.
- **Validate** (`OA-T`) — Checks the script without running it.
- **Execute** (`OA-E`) — Requires all changes to be saved, then runs the script.

For a script in the normal scripts folder, **Save As** uses a simple name
dialog and writes to `*:System:ScriptSmith:Scripts:`. For a script opened from
another folder, **Save As** uses the Standard File Put dialog so you can choose
any destination.

To save a script in the normal scripts folder anywhere on your system instead,
hold the **Option** key while selecting **Save As**.

The editor assigns script files type `$C6` and auxiliary type `$00FF` the first
time you save them.

## Edit Menu

The Edit menu provides normal text operations:

- **Cut**, **Copy**, **Paste**, and **Clear**
- **Select All**
- **Go To Line**
- **Find**
- **Find Next**

Undo and Redo require the UNDO Manager by Ewen Wannop to be installed. If it is
not available, those items remain disabled, but Cut, Copy, Paste, Clear, and
Select All still work.

**Go To Line** prompts for a line number and moves the insertion point there.
This is useful when an error message refers to a line.

**Find** opens a dialog where you enter search text and choose whether the
search is case-insensitive. **Find Next** repeats the last search.

## Built-ins and Extensions Menus

The **Built-ins** menu lists script commands such as `declare`, `if`, `while`,
`log`, `length`, and `substring`. The **Extensions** menu lists commands from
the loaded extensions.

Selecting an item inserts the command name followed by a space at the insertion
point. If text is selected, the selected text is replaced. This is a quick way to
avoid spelling errors in command names.

## Help

The Apple menu's **Help** item (`OA-H`) opens the help window. If the cursor is
on a command name, Script Smith jumps directly to the help for that command.

This is useful when you are unsure about an option name or result value. The
help includes both built-in commands and installed extension commands.

## Validate Before Running

**Validate** runs the interpreter in dry-run mode. It:

- Parses each line.
- Reports syntax errors and mismatched block endings.
- Resolves built-in and extension command names and prefixes.
- Runs extension commands with `dryRun` set, so extensions can validate
  arguments without changing files.
- Does not evaluate runtime conditions or execute branches.

Validate can catch:

- Unknown commands and ambiguous command prefixes
- Bad option names or missing parameters
- Undeclared variables used in assignments
- Mismatched `fi`, `done`, or `while`

It cannot catch every runtime problem. A file may still be missing, a path may
be unwritable, or an extension may fail for a reason that depends on the disk.

## Running From the Editor

**File → Execute** requires all changes to be saved before it runs. If the
script produces output, the log window opens; if not, no log window opens.
Script Smith still plays the completion or failure sound when the script ends.
If the script fails, it stops at the first error unless the script has set
`onerror continue`.

A typical editing cycle is:

1. Edit the script.
2. Press `OA-S`.
3. Use **Validate**.
4. Fix any syntax or parameter errors.
5. Use **Execute**.
6. Read the log window.
7. Return to the editor and repeat.

## Practical Editor Tips

- Keep one logical action per line.
- Use full-line comments only; `#` starts a comment only at the beginning of a
  line.
- Use meaningful variable names, up to 14 characters.
- Use the Built-ins and Extensions menus to insert command names.
- Use **Validate** after each substantial edit.
- Use **Go To Line** to jump to the line named in an error message.
- Use **Find** to locate repeated commands or paths before changing them.

## Next Steps

See [The Interactive Shell](05-the-interactive-shell.md) for testing individual
commands. See [Built-in Commands](06-built-in-commands.md) for the language
reference.
