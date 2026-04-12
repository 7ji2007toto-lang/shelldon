#include <editline/readline.h>
#include <limits.h>
#include <linux/limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
int main(int argc, char *argv[]) {
  while (1) {
    char cwd[PATH_MAX];
    getcwd(cwd, PATH_MAX);
    char *input = "";
    char prompt[PATH_MAX + 8];
    snprintf(prompt, sizeof(prompt), "%s > ", cwd);
    input = readline(prompt);
    if (!input || *input == '\0')
      continue;
    char *sin = input;
    char *p = input;
    char *array[2048];
    int i = 0;
    while (*p) {
      if (*p == ' ' || *p == '\n' || *p == '\t') {
        if (p != sin) {
          int len = p - sin;
          char *tok = strndup(sin, len);
          array[i] = tok;
          i++;
        }
        sin = p + 1;
      }
      p++;
    }
    if (p != sin) {
      char *left_over = strndup(sin, p - sin);
      array[i] = left_over;
    }
    array[i + 1] = NULL;
    add_history(input);
    if (strcmp(array[0], "cd") == 0) {
      if (array[1] == NULL)
        chdir("/home/taha/");
      else
        chdir(array[1]);
    } else {
      pid_t id = fork();
      if (id == -1) {
        printf("fork failed\n");
      } else if (id == 0) {
        execvp(array[0], array);
        fprintf(stderr, "%s: command not found\n", array[0]);
      } else {
        wait(NULL);
      }
      free(input);
    }
  }
  return EXIT_SUCCESS;
}
