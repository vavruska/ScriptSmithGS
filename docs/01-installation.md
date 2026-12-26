# Installation

Script Smith is an Apple IIGS New Desk Accessory (NDA) that runs under GS/OS. It
provides a script editor, an interactive shell, a log window, and a set of
loadable extensions.

## System Requirements

- Apple IIGS with GS/OS installed
- A writable GS/OS volume or partition
- Desk accessory and tool space for the NDA and its extensions
- A folder for script files

## Release Archive

The release archive is laid out like this:

```
ScriptSmith         Main NDA; copy to System:Desk.Accs
Docs                User documentation in Teach format
Tests               Unit-test scripts
Files:
    ScriptSmith     Support files; copy to the System folder
    Help.Files      Optional files for use with the !HELP! NDA
    Tools           Optional tool sets
    Install.Help    Script that installs the !HELP! files
    Install.Tools   Script that installs the optional tools
```

Copy `ScriptSmith` to `*:System:Desk.Accs:` and `Files:ScriptSmith` to
`*:System:`. Restart the IIGS.

The private folder contains the extensions, scripts, and settings used by
Script Smith:

```
*:System:ScriptSmith:
    Extensions:    extension files
    Scripts:       scripts shown in the main window
    Init.Sets:     settings saved by the sysinit extension
```

## Optional Components

Use the scripts in `Files` after the core install and reboot:

- `Install.Help` installs the files from `Files:Help.Files` for use with the
  !HELP! NDA.
- `Install.Tools` installs the tool sets from `Files:Tools`, including optional
  tools such as the UNDO Manager and HashTool.

The optional components may replace existing files. The help files make the
editor's Help command more useful.

## Script File Format

Scripts are ordinary text files with:

- File type `$C6`
- Auxiliary type `$00FF`
- One command per line

The main script list normally shows only files in
`*:System:ScriptSmith:Scripts:` with that type. Use the main window's
**Open** button to open a script from any folder. Double-clicking a script in
the Finder executes it.

## Verifying the Install

1. Restart the IIGS so GS/OS notices the new NDA.
2. Open Script Smith from the Apple menu.
3. Confirm that the main window opens and shows the script list.
4. Press **Shell** and confirm that the shell window opens.
5. From the shell, run:
   ```
   help
   ```
   The shell should list the shell-safe built-ins and the installed extension
   commands.

## Troubleshooting

- **Script Smith does not appear in the Apple menu** — check that the NDA is in
  `*:System:Desk.Accs:` and that it is not disabled in the system's
  configuration.
- **An extension is missing from Help or the Extensions menu** — verify that the
  extension files were copied to the Extensions folder.
- **Scripts do not appear in the main list** — confirm that the file type is
  `$C6`, the auxiliary type is `$00FF`, and the files are in the scripts folder.
- **A command reports "not a valid command"** — run `help` in the shell to see
  the commands available from the shell, or check the editor's Extensions menu
  for the command name.

## Next Steps

See [Getting Started](02-getting-started.md) for a tour of the main window and
basic script structure.
