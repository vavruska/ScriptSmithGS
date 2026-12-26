# sysinit

Manages system-initialization sets - named snapshots of the system components
(Inits, Desk Accessories, Control Panels, and so on) and whether each should
be enabled or disabled at startup.

A **set** groups components by type. A component's enabled/disabled state is
stored in the component file's auxiliary type: the `$8000` bit set means
disabled, clear means enabled. `sysinit apply` writes those bits.

Sets are saved as individual text files in `*:system:ScriptSmith:init.sets`, one
file per set, named after the set. Each file contains only
`sysinit enable|disable <type> <name>` lines.

## Usage

```
sysinit create <set> [-current] [-force] [-type <type>]
sysinit update [-type <type>]
sysinit load <set> [-merge]
sysinit save [set]
sysinit list
sysinit apply
sysinit enable <type> <name> [name ...] | <type> -all
sysinit disable <type> <name> [name ...] | <type> -all
sysinit show [type]
```

## Commands

- `create <set> [-current] [-force] [-type <type>]` - Create a new, empty set. With `-current` it instead snapshots the current state of every type directory (or, with `-type`, just that one type). With `-force` an existing set of the same name is replaced.
- `update [-type <type>]` - Scan every type directory (or, with `-type`, just that one type) and add any component missing from the current set, recording its current state. Existing components are left unchanged.
- `load <set> [-merge]` - Load a saved set. Without `-merge` the in-memory set is reset to the named set first; with `-merge` the file's components are applied on top of the current set.
- `save [set]` - Save the current set. The name defaults to the current set's name; an unnamed set (started by `enable`/`disable`) requires an explicit `[set]`.
- `list` - List the saved sets.
- `apply` - Apply the current set: write the enabled/disabled auxiliary-type bit to each component file.
- `enable <type> <name> ...` - Mark one or more components as enabled in the current set. With `<type> -all`, mark every component of the type as enabled. If no set exists, a blank, unnamed set is started.
- `disable <type> <name> ...` - Mark one or more components as disabled in the current set. With `<type> -all`, mark every component of the type as disabled. If no set exists, a blank, unnamed set is started.
- `show [type]` - Show the current set's components (all types, or just one type).

`update`, `save`, `apply`, and `show` require a set to have been created or
loaded first; otherwise they report `no set created or loaded`.
`enable`/`disable` instead start a blank, unnamed set when none exists, so
components can be recorded before a name is chosen. An unnamed set must be
saved with `save <set>`.

## Types

A type is one of the following names. Each maps to a directory under
`*:system` and to the file types that may be manipulated there.

- `Inits` - `*:system:System.Setup` - file types `$B6`, `$B7`.
- `Desk.Accs` - `*:system:Desk.Accs` - file types `$B8`, `$B9`.
- `Cdevs` - `*:system:Cdevs` - file type `$C7`.
- `FinderExtras` - `*:system:FinderExtras` - file types `$BC`, `$B6`.
- `Drivers` - `*:system:Drivers` - file type `$BB`.
- `FSTs` - `*:system:FSTs` - file type `$BD`.

Type names are matched case-insensitively by prefix, requiring at least two
characters (so `de` selects `Desk.Accs` and not `Drivers`). An ambiguous or
too-short prefix is an error.

## Examples

```
sysinit create baseline
sysinit enable Desk.Accs Control.Panel
sysinit disable Inits Some.Init
sysinit save
sysinit apply

sysinit create snapshot -current
sysinit disable Inits -all
sysinit show Desk.Accs

sysinit create inits-only -type Inits
sysinit update -type Desk.Accs

sysinit enable Inits Some.Init
sysinit disable Desk.Accs Control.Panel
sysinit save minimal
```

## Behavior notes

- `enable`/`disable` validate each named file: it must exist in the type's
  directory with one of the allowed file types. A missing file, a wrong file
  type, or an invalid name is reported and the command fails.
- With `<type> -all`, every component currently in the type's directory is
  added to the set with the given state (upserting any already present).
  `Resource.Mgr` is always skipped and is never enabled or disabled.
- `enable`/`disable` only change the in-memory set; nothing on disk changes
  until `apply`.
- Set names and component names are ProDOS names: at most 15 characters,
  starting with a letter, then letters, digits, and periods.
- In validate (dry-run) mode only the command syntax is checked; nothing is
  created, written, scanned, or applied.

## Result

`success` is `1` when the command completed, `0` on failure; `$error` is
`$8000` for an argument or operation error, or the GS/OS error code where one
is available.
