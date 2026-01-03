#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1000

void get_process_name(char name[], const char status[]) {
  int name_st = 5;
  for (int i = name_st; i < BUF_SIZE; i++) {
    if (status[i] != ' ' && status[i] != '\t') {
      name_st = i;
      break;
    }
  }
  
  int line_break_pos = -1;
  for (int i = name_st; i < BUF_SIZE; i++) {
    if (status[i] == '\n') {
      line_break_pos = i;
      break;
    }
  }
  size_t len = line_break_pos - name_st;
  strncpy(name, &status[6], len);
  name[len] = '\0';
  
}

void format_filename(char filename[], pid_t pid, bool get_children) {
  if (get_children) {
    sprintf(filename, "/proc/%d/task/%d/children", pid, pid);
  } else {
    sprintf(filename, "/proc/%d/status", pid);
  }
}

void print_process_name_with_level(const char name[], size_t level) {
  for (size_t i = 0; i < level; i++) {
    printf("|  ");
  }
  printf("%s\n", name);
}

void get_process_children(int children[], pid_t pid, int* children_cnt) {
  char buffer[BUF_SIZE];
  char filename[100];
  format_filename(filename, pid, 1);
  int fd = open(filename, O_RDONLY);
  if (fd == -1) {
    perror("Can't fetch process children");
    exit(errno);
  }

  int t = read(fd, buffer, BUF_SIZE);
  if (t == -1) {
    perror("Can't fetch process children");
    exit(errno);
  }
  buffer[t] = 0;
  if (strlen(buffer) == 0) {
    *children_cnt = 0;
    return;
  }
  int current_pid = 0;
  char* nptr = buffer;
  while (nptr < buffer + strlen(buffer)) {
    
    long pid = strtol(nptr, &nptr, 10);
    children[current_pid++] = pid;
    nptr++;
  }
  *children_cnt = current_pid;
  close(fd);
}

void traverse(pid_t pid, int level) {
  char buffer[BUF_SIZE];
  char filename[100];
  format_filename(filename, pid, 0);
  int fd = open(filename, O_RDONLY);
  if (fd == -1) {
    perror("Can't fetch process");
    exit(errno);
  }

  int t = read(fd, buffer, BUF_SIZE);
  if (t == -1) {
    perror("Can't fetch process");
    exit(errno);
  }

  char process_name[100];
  get_process_name(process_name, buffer);
  print_process_name_with_level(process_name, level);

  int children[100], children_cnt = 0;
  get_process_children(children, pid, &children_cnt);
  for (int i = 0; i < children_cnt; i++) {
    traverse(children[i], level + 1);
  }
  close(fd);
}


int main() {
  traverse(1, 0);
  return 0;
}
