#include <editline/readline.h>
#include <limits.h>
#include <linux/limits.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

void handle_sigint(int sig) { printf("\n"); }

int main(int argc, char *argv[]) {
  signal(SIGINT, handle_sigint);
  while (1) {
    char cwd[PATH_MAX];
    getcwd(cwd, PATH_MAX);
    char *input = "";
    char prompt[PATH_MAX + 8];
    snprintf(prompt, sizeof(prompt), "%s > ", cwd);
    input = readline(prompt);
    if (input == NULL)
      break;

    if (!input || *input == '\0')
      continue;
    if (strcmp(input, "exit") == 0) {
      break;
    }
    char *token_start = input;
    char *cur = input;
    char *commands[256][2048];
    int arg = 0;
    int cmd = 0;
    int HasPipe = 0;
    int Pipes = 0;
    while (*cur) {
      if (*cur == '|') {
        HasPipe = 1;
        Pipes += 1;
        commands[cmd][arg] = NULL;
        cmd++;
        arg = 0;
        token_start = cur + 1;
      }
      if (*cur == ' ' || *cur == '\n') {
        if (cur != token_start) {
          int len = cur - token_start;
          char *tok = strndup(token_start, len);
          commands[cmd][arg] = tok;
          arg++;
        }
        token_start = cur + 1;
      }
      cur++;
    }
    if (cur != token_start) {
      char *leftover = strndup(token_start, cur - token_start);
      commands[cmd][arg] = leftover;
    }
    commands[cmd][arg + 1] = NULL;
    add_history(input);
    if (strcmp(commands[0][0], "cd") == 0) {
      if (commands[0][1] == NULL)
        chdir("/home/taha/");
      else
        chdir(commands[0][1]);
    } else {
      if (HasPipe) {
        int fd[2];
        pipe(fd);

        pid_t pid1 = fork();
        if (pid1 == 0) {
          signal(SIGINT, SIG_DFL);
          dup2(fd[1], STDOUT_FILENO);
          close(fd[0]);
          close(fd[1]);
          execvp(commands[0][0], commands[0]);
        }

        pid_t pid2 = fork();
        if (pid2 == 0) {
          signal(SIGINT, SIG_DFL);
          dup2(fd[0], STDIN_FILENO);
          close(fd[0]);
          close(fd[1]);
          execvp(commands[1][0], commands[1]);
        }

        close(fd[0]);
        close(fd[1]);
        wait(NULL);
        wait(NULL);
      } else {

        pid_t id = fork();
        if (id == -1) {
          printf("fork failed\n");
        } else if (id == 0) {
          signal(SIGINT, SIG_DFL);
          execvp(commands[cmd][0], commands[cmd]);
          fprintf(stderr, "%s: command not found\n", commands[cmd][0]);
        }
        wait(NULL);
        free(input);
      }
    }
  }
  return EXIT_SUCCESS;
}
