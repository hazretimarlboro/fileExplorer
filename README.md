---

# C File System Project

## Overview

This is a **simple command-line file system simulator in C**. It allows basic directory and file operations similar to a Unix shell, such as:

* Listing directory contents (`ls`)
* Changing directories (`cd`)
* Creating directories (`mkdir`)
* Creating files (`touch`)
* Removing files or directories (`rm`)
* Clearing the console (`clear`)

It works cross-platform for **Linux, macOS, and Windows** with minimal changes.

---

## Features

* Navigate directories and track the current working directory.
* Create files and directories, with duplicate checks.
* Delete files and directories recursively.
* Cross-platform screen clearing and directory creation.
* Error handling for invalid commands, non-existing paths, and invalid arguments.

---

## Supported Commands

| Command        | Description                                  |
| -------------- | -------------------------------------------- |
| `ls`           | List the current directory contents.         |
| `cd <dir>`     | Change to the specified directory.           |
| `mkdir <name>` | Create a new directory in the current path.  |
| `touch <name>` | Create a new empty file in the current path. |
| `rm <name>`    | Delete a file or directory (recursively).    |
| `clear`        | Clear the console screen.                    |

**Error messages** are printed for:

* Invalid command (`COMMAND_NOT_FOUND`)
* Invalid arguments (`INVALID_ARGUMENTS`)
* Path not found (`NOT_FOUND`)
* Target is not a directory (`NOT_A_DIR`)
* Object already exists (`ALREADY_EXISTS`)

---

## Installation / Compilation

Use a C compiler (GCC, Clang, or MSVC):

```bash
gcc -o filesystem main.c
```

On Windows, ensure you link required libraries and include `_mkdir` mapping.

---

## Usage

Run the program:

```bash
./filesystem
```

You'll see a prompt displaying the current path:

```
/home/user$
```

Enter any of the supported commands (`ls`, `cd`, `mkdir`, etc.). For example:

```bash
/home/user$ mkdir test
/home/user$ cd test
/home/user/test$ touch file.txt
/home/user/test$ ls
file.txt - FILE
/home/user/test$ cd ..
/home/user$ rm test
```

---

## Notes / Limitations

* Maximum path length is `PATH_MAX` (4096 by default).
* Supports up to 20 command arguments.
* Recursive deletion of directories is handled.
* Only basic error handling; symbolic links, permissions, and advanced file attributes are **not supported**.
* Uses **C standard library and POSIX functions** (`dirent.h`, `sys/stat.h`) for cross-platform compatibility.

---

## Cross-Platform Considerations

* **Linux/macOS:** Uses `mkdir(path, 0755)` and `clear`.
* **Windows:** Uses `_mkdir(path)` and `cls`.

---

## License

This project is free to use, modify, and distribute. No warranty provided.

---
