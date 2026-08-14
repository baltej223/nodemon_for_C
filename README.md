# Nodemon But for C

## Usage

- lets suppose you have a file, named `run.c`

```
#include "watcher.h"

int main(){
  // do all the things here
  // ...


  watchme("run.c"); // source code file name
}
```

## Notes

- Make sure you have `gcc` **installed**.
- To make the whole workflow even simpler, make a Makefile like

  ```Makefile
  watch:
    gcc run.c watcher.c -o main && ./main
  ```

  and then you can use `make watch` command.
  - Preferred directory structure.

```
├── run.c
├── Makefile
├── watcher.c
└── watcher.h
```

- watcher.c and run.c (or your c file), should be in the same folder for compilation.

[Github](https://github.com/baltej223)

