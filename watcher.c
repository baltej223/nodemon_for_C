#include "watcher.h"

const char *OUTPUT_FILE = "main";

extern void recompile_and_run(const char *SOURCE_FILE) {
  printf("\nRecompiling...\n");
  fflush(stdout);

  pid_t pid = fork();

  if (pid == 0) {
    char *args[] = {"gcc", (char *)SOURCE_FILE, "watcher.c",
                    "-o",  (char *)OUTPUT_FILE, NULL};

    execvp("gcc", args);

    perror("gcc failed");
    exit(1);
  }

  int status;
  waitpid(pid, &status, 0);

  if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
    printf("Compile success. Running program...\n\n");

    pid = fork();
    if (pid == 0) {
      execl("./main", "main", NULL);
      perror("run failed");
      exit(1);
    }

    waitpid(pid, NULL, 0);
  } else {
    printf("Compilation failed.\n");
  }
}

extern void watchme(const char *SOURCE_FILE) {
  int fd, wd;
  char buffer[BUF_LEN];

  fd = inotify_init();
  if (fd < 0) {
    perror("inotify_init");
    exit(EXIT_FAILURE);
  }

  wd = inotify_add_watch(fd, ".", IN_CLOSE_WRITE | IN_MOVED_TO);
  if (wd == -1) {
    perror("inotify_add_watch");
    exit(EXIT_FAILURE);
  }

  printf("\nWatching for changes\n");

  while (1) {
    int length = read(fd, buffer, BUF_LEN);

    if (length < 0) {
      perror("read");
      exit(EXIT_FAILURE);
    }

    int i = 0;

    while (i < length) {
      struct inotify_event *event = (struct inotify_event *)&buffer[i];

      if (event->len) {
        if ((event->mask & IN_CLOSE_WRITE) || (event->mask & IN_MOVED_TO)) {

          if (strcmp(event->name, SOURCE_FILE) == 0) {
            recompile_and_run(SOURCE_FILE);
          }
        }
      }

      i += EVENT_SIZE + event->len;
    }
  }

  inotify_rm_watch(fd, wd);
  close(fd);
}
