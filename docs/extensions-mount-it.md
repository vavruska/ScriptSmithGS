# mount-it

Mounts and unmounts disk images with MountIt.

## Requirements

MountIt 1.7 or newer must be installed. MountIt can be downloaded from
https://www.brutaldeluxe.fr/products/apple2gs/mountit.html.

## Usage

```
mount [-asis | -readonly | -readwrite] [-image <image>] [image]
unmount [-noupdate] -image <image>
unmount -drive <drive>
```

Option names are case-insensitive and may be abbreviated to a unique prefix,
so `-ro` selects `-readonly` and `-rw` selects `-readwrite`.

## mount

`mount` mounts a disk image.

- `-asis` - Use the image's native access mode (default).
- `-readonly` - Mount read-only. Abbreviation: `-ro`.
- `-readwrite` - Mount read-write. Abbreviation: `-rw`.
- `-image <image>` - Disk image to mount.

If `-image` is omitted, the final argument is used as the disk image. Only one
mount mode may be specified.

```
mount -readonly -image :hd:disk.2mg
mount -rw :hd:disk.2mg
mount :hd:disk.2mg
```

## unmount

`unmount` unmounts a disk image or mounted drive.

- `-noupdate` - Do not write changes to the disk image before unmounting.
  Used with `-image` only. Changes are written by default.
- `-image <image>` - Disk image to unmount. Use the same file path that was
  used to mount the image.
- `-drive <drive>` - Mounted drive to unmount, such as `:MYVOL:`.

If neither `-image` nor `-drive` is given, the final argument is used. If it
names a mounted volume, it is treated as a drive; otherwise it is treated as
an image.

```
unmount -noupdate -image :hd:disk.2mg
unmount -image :hd:disk.2mg
unmount -drive :MOUNTED:
unmount :MOUNTED:
```
