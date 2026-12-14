# my_ls

The Unix `ls` command, rewritten in C.
Epitech project, 1st year (Unix system programming), October-November 2026.

## Features

| Option | What it does |
|---|---|
| *(none)* | lists the files of a directory, in alphabetical order |
| `-a` | also shows hidden files (`.`, `..`, `.bashrc`…) |
| `-l` | long format: type, permissions (with setuid, setgid and sticky bit), links, owner, group, size, date, link target |
| `-R` | goes into every sub-directory (recursive) |
| `-d` | shows the directory itself, not its content |
| `-t` | sorts by modification time, newest first |

Options can be combined (`-la`, `-lR`…) and several paths can be given.
Devices in `/dev` show their major and minor numbers instead of a size.

## Build and run

```sh
make
./my_ls -l
./my_ls -aR some_directory
```

## Example

```
$ ./my_ls -l
total 0
-rw-rw-r-- 1 tristan tristan 0 Dec 14 15:35 Makefile
-rw-rw-r-- 1 tristan tristan 0 Dec 14 15:35 README.md
drwxrwxr-x 2 tristan tristan 60 Dec 14 15:35 src
```

## What I learned

- Reading a directory with `opendir`, `readdir` and `closedir`.
- Getting file information with `stat` and `lstat`, and the difference between them for symbolic links (`readlink`).
- Turning numbers into readable text: permission bits into `rwxr-xr-x`, user and group ids into names (`getpwuid`, `getgrgid`), dates with `ctime`.
- Storing files in a **linked list** and sorting it (by name, by time).
- Recursion to walk through a whole directory tree.
- Splitting a program into small functions and files to follow the Epitech coding style.

## Limits

- `-r` (reverse order) is not implemented.
- Not every option of the real `ls` exists: only the ones above.
