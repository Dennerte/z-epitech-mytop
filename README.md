# My Top

A `top`-style Linux process monitor written in C with ncurses. It reads system and process data, displays uptime, load, CPU and memory statistics, and presents a sortable process list in a terminal interface.

Completed as part of the Epitech Barcelona minor.

## Techniques covered

- Reading Linux system and process statistics for a sortable process view.
- Building a terminal dashboard with ncurses for CPU, memory, uptime, and load.

## Build and run

From the repository root in a Linux shell, with Make, Clang, ncurses development headers, and the crypt development library installed:

```sh
make
./my_top
```

Use a Linux terminal with access to `/proc`.
