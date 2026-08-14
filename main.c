#include "watcher.h"

int main() {
  printf("Like Nodemon, but for C.");
  printf("Puts the c file into a watchmode, so you don't need to recompile the "
         "file after every change done.");
  int n = 21;
  int m = 2;

  printf("\nsum = %d", n + m);
  watchme("main.c");
}
