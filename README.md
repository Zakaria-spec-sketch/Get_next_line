# Get_next_line
# 📄 get_next_line – 42 School Project

This project implements the **get_next_line** function in C, which reads a file line by line from a file descriptor.

The goal is to understand file handling, static variables, and memory management in low-level programming.

---

## 📚 Project Overview

The `get_next_line` function returns a single line from a file each time it is called, including the newline character `\n` when present.

It reads from a file descriptor using a buffer of defined size (`BUFFER_SIZE`) and keeps track of remaining data between calls using static variables.

---

## ⚙️ Function Prototype

```c
char *get_next_line(int fd);
