/*
  Marmara Üniversitesi - Bilgisayar Mühendisliği
  Sistem Programlama - Mini Unix Shell Projesi
  Öğrenci Adı Soyadı: Ahmet Gemici
  Öğrenci No: 170423041
  Açıklama: Bu proje, fork, execvp, waitpid ve pipe sistem çağrılarını
  kullanarak background process yönetimi yapabilen, zombi prosesleri
  temizleyen ve temel built-in komutları barındıran bir kabuk programıdır.
 /

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_LINE 1024
#define MAX_ARGS 100
#define HISTORY_SIZE 10

char history[HISTORY_SIZE][MAX_LINE];
int history_count = 0;

void add_history(char *cmd) {
    if (history_count < HISTORY_SIZE) {
        strcpy(history[history_count], cmd);
        history_count++;
    } else {
        for (int i = 1; i < HISTORY_SIZE; i++) {
            strcpy(history[i - 1], history[i]);
        }
        strcpy(history[HISTORY_SIZE - 1], cmd);
    }
}

int execute_builtin(char **args) {
    if (args[0] == NULL) return 1;

    if (strcmp(args[0], "exit") == 0) {
        printf("Shell kapatılıyor...\n");
        exit(0);
    }
    
    if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "cd: argüman eksik\n");
        } else {
            if (chdir(args[1]) != 0) {
                perror("cd hatası");
            }
        }
        return 1;
    }

    if (strcmp(args[0], "history") == 0) {
        for (int i = 0; i < history_count; i++) {
            printf("%d: %s\n", i + 1, history[i]);
        }
        return 1;
    }

    return 0;
}

void execute_command(char *cmd) {
    char *args[MAX_ARGS];
    char *args_pipe[MAX_ARGS];
    int is_bg = 0;
    int has_pipe = 0;

    int len = strlen(cmd);
    while (len > 0 && (cmd[len - 1] == ' ' || cmd[len - 1] == '\t')) {
        cmd[--len] = '\0';
    }
    
    if (len > 0 && cmd[len - 1] == '&') {
        is_bg = 1;
        cmd[len - 1] = '\0';
    }

    char *pipe_pos = strchr(cmd, '|');
    if (pipe_pos != NULL) {
        has_pipe = 1;
        *pipe_pos = '\0';
        char *cmd2 = pipe_pos + 1;

        int i = 0;
        char *token = strtok(cmd, " \t\n");
        while (token != NULL) {
            args[i++] = token;
            token = strtok(NULL, " \t\n");
        }
        args[i] = NULL;

        int j = 0;
        token = strtok(cmd2, " \t\n");
        while (token != NULL) {
            args_pipe[j++] = token;
            token = strtok(NULL, " \t\n");
        }
        args_pipe[j] = NULL;

    } else {
        int i = 0;
        char *token = strtok(cmd, " \t\n");
        while (token != NULL) {
            args[i++] = token;
            token = strtok(NULL, " \t\n");
        }
        args[i] = NULL;
    }

    if (args[0] == NULL) return;

    if (execute_builtin(args)) return;

    if (has_pipe) {
        int fd[2];
        if (pipe(fd) == -1) {
            perror("Pipe oluşturulamadı");
            return;
        }

        pid_t p1 = fork();
        if (p1 < 0) { perror("Fork hatası"); return; }
        
        if (p1 == 0) {
            close(fd[0]);
            dup2(fd[1], STDOUT_FILENO);
            close(fd[1]);
            
            if (execvp(args[0], args) == -1) {
                perror("Komut bulunamadı");
                exit(EXIT_FAILURE);
            }
        }

        pid_t p2 = fork();
        if (p2 < 0) { perror("Fork hatası"); return; }

        if (p2 == 0) {
            close(fd[1]);
            dup2(fd[0], STDIN_FILENO);
            close(fd[0]);
            
            if (execvp(args_pipe[0], args_pipe) == -1) {
                perror("Komut bulunamadı");
                exit(EXIT_FAILURE);
            }
        }

        close(fd[0]);
        close(fd[1]);
        
        if (!is_bg) {
            waitpid(p1, NULL, 0);
            waitpid(p2, NULL, 0);
        } else {
            printf("[Background Processes: %d, %d]\n", p1, p2);
        }
        
    } else { 
        pid_t pid = fork();
        if (pid < 0) {
            perror("Fork hatası");
            return;
        }
        
        if (pid == 0) {
            if (execvp(args[0], args) == -1) {
                perror("Komut bulunamadı");
                exit(EXIT_FAILURE);
            }
        } else {
            if (!is_bg) {
                int status;
                waitpid(pid, &status, 0);
            } else {
                printf("[Background PID: %d]\n", pid);
            }
        }
    }
}

int main() {
    char line[MAX_LINE];
    char orig_line[MAX_LINE];

    while (1) {
        printf("minishell> ");
        fflush(stdout);

        if (fgets(line, MAX_LINE, stdin) == NULL) {
            printf("\n");
            break;
        }

        line[strcspn(line, "\n")] = 0; 
        
        if (strlen(line) == 0) continue;

        strcpy(orig_line, line);
        add_history(orig_line);

        execute_command(line);
        
        // Zombi Proses Temizleyici
        while(waitpid(-1, NULL, WNOHANG) > 0);
    }
    return 0;
}