#ifndef WATCHER_H
#define WATCHER_H

// definations

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/inotify.h>
#include <sys/wait.h>
#include <unistd.h>

#define EVENT_SIZE (sizeof(struct inotify_event))
#define BUF_LEN (1024 * (EVENT_SIZE + NAME_MAX + 1))

// // // // //

extern void watchme(const char *);
extern void recompile_and_run(const char *);
#endif
