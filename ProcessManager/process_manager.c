#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <windows.h>
    #include <process.h>
#else
    #include <unistd.h>
    #include <sys/types.h>
    #include <sys/wait.h>
#endif

#define MAX_NAME_LEN 100
#define CONFIG_FILE "/app/data/process_groups.json"

typedef struct {
    char group_name[MAX_NAME_LEN];
    int pids[100];
    int count;
} ProcessGroup;

typedef struct {
    ProcessGroup groups[50];
    int group_count;
} ProcessManager;

// Створюємо дочірній процес для виконання команди
void execute_command(const char* cmd) {
#ifdef _WIN32
    STARTUPINFO si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));
    
    char command[512];
    sprintf(command, "cmd /c %s", cmd);
    
    if (!CreateProcess(NULL, command, NULL, NULL, FALSE, 
                       CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
        printf("Помилка виконання команди\n");
        return;
    }
    
    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
#else
    pid_t pid = fork();
    if (pid == 0) {
        // Дочірній процес
        system(cmd);
        exit(0);
    } else if (pid > 0) {
        // Батьківський процес
        wait(NULL);
    }
#endif
}

void list_processes() {
    printf("=== Список процесів у контейнері ===\n");
    
#ifdef _WIN32
    execute_command("tasklist | head -20");
#else
    // У контейнері Alpine потрібно встановити procps
    system("ps -ef | head -20");
#endif
}

void kill_process(int pid) {
    printf("Симуляція зупинки процесу %d\n", pid);
    printf("У реальній системі виконано б: ");
    
#ifdef _WIN32
    printf("taskkill /F /PID %d\n", pid);
#else
    printf("kill -9 %d\n", pid);
#endif
    
    // Демонстрація створення дочірнього процесу
    pid_t child_pid;
#ifdef _WIN32
    child_pid = _spawnlp(_P_NOWAIT, "cmd", "cmd", "/c", "echo", "Процес зупинено", NULL);
#else
    child_pid = fork();
    if (child_pid == 0) {
        printf("Дочірній процес: зупиняємо процес %d\n", pid);
        exit(0);
    } else if (child_pid > 0) {
        wait(NULL);
    }
#endif
}

void save_groups(ProcessManager *manager) {
    // Створюємо директорію data, якщо її немає
    system("mkdir -p /app/data");
    
    FILE *fp = fopen(CONFIG_FILE, "w");
    if (!fp) {
        printf("Помилка: не вдалося відкрити файл %s\n", CONFIG_FILE);
        return;
    }
    
    fprintf(fp, "{\n");
    fprintf(fp, "  \"groups\": [\n");
    
    for (int i = 0; i < manager->group_count; i++) {
        fprintf(fp, "    {\n");
        fprintf(fp, "      \"name\": \"%s\",\n", manager->groups[i].group_name);
        fprintf(fp, "      \"pids\": [");
        
        for (int j = 0; j < manager->groups[i].count; j++) {
            fprintf(fp, "%d", manager->groups[i].pids[j]);
            if (j < manager->groups[i].count - 1) fprintf(fp, ", ");
        }
        
        fprintf(fp, "]\n");
        fprintf(fp, "    }%s\n", (i < manager->group_count - 1) ? "," : "");
    }
    
    fprintf(fp, "  ]\n");
    fprintf(fp, "}\n");
    
    fclose(fp);
    printf("Групи збережено у %s\n", CONFIG_FILE);
}

void load_groups(ProcessManager *manager) {
    FILE *fp = fopen(CONFIG_FILE, "r");
    if (!fp) {
        manager->group_count = 0;
        printf("Створено новий менеджер груп. Файл конфігурації буде створено при збереженні.\n");
        return;
    }
    
    // Простий парсинг JSON
    char line[256];
    char current_group[MAX_NAME_LEN] = "";
    int group_index = -1;
    
    while (fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\n")] = 0;
        
        // Видаляємо зайві пробіли
        char *trimmed = line;
        while (*trimmed == ' ' || *trimmed == '\t') trimmed++;
        
        // Знаходимо назву групи
        if (strstr(trimmed, "\"name\":")) {
            char *name_start = strchr(trimmed, ':') + 2;
            char *name_end = strchr(name_start + 1, '\"');
            if (name_end) {
                *name_end = '\0';
                strcpy(manager->groups[manager->group_count].group_name, name_start + 1);
                manager->groups[manager->group_count].count = 0;
                manager->group_count++;
                strcpy(current_group, name_start + 1);
                group_index = manager->group_count - 1;
            }
        }
        // Знаходимо PID
        else if (strstr(trimmed, "\"pids\":") && group_index >= 0) {
            char *pids_start = strchr(trimmed, '[');
            if (pids_start) {
                char *token = strtok(pids_start + 1, ",]");
                while (token) {
                    // Видаляємо зайві пробіли з токена
                    char *clean_token = token;
                    while (*clean_token == ' ') clean_token++;
                    
                    int pid = atoi(clean_token);
                    if (pid > 0) {
                        manager->groups[group_index].pids[manager->groups[group_index].count++] = pid;
                    }
                    token = strtok(NULL, ",]");
                }
            }
        }
    }
    
    fclose(fp);
}

void create_group(ProcessManager *manager, const char *name) {
    if (manager->group_count >= 50) {
        printf("Досягнуто максимальну кількість груп (50)\n");
        return;
    }
    
    // Перевіряємо, чи група вже існує
    for (int i = 0; i < manager->group_count; i++) {
        if (strcmp(manager->groups[i].group_name, name) == 0) {
            printf("Група '%s' вже існує\n", name);
            return;
        }
    }
    
    // Створюємо нову групу
    strncpy(manager->groups[manager->group_count].group_name, name, MAX_NAME_LEN - 1);
    manager->groups[manager->group_count].group_name[MAX_NAME_LEN - 1] = '\0';
    manager->groups[manager->group_count].count = 0;
    manager->group_count++;
    
    save_groups(manager);
    printf("Група '%s' успішно створена\n", name);
}

void add_to_group(ProcessManager *manager, const char *group_name, int pid) {
    for (int i = 0; i < manager->group_count; i++) {
        if (strcmp(manager->groups[i].group_name, group_name) == 0) {
            if (manager->groups[i].count >= 100) {
                printf("Група '%s' переповнена (максимум 100 процесів)\n", group_name);
                return;
            }
            
            // Перевіряємо, чи PID вже є в групі
            for (int j = 0; j < manager->groups[i].count; j++) {
                if (manager->groups[i].pids[j] == pid) {
                    printf("PID %d вже є в групі '%s'\n", pid, group_name);
                    return;
                }
            }
            
            // Додаємо PID
            manager->groups[i].pids[manager->groups[i].count++] = pid;
            save_groups(manager);
            printf("PID %d додано до групи '%s'\n", pid, group_name);
            return;
        }
    }
    
    printf("Група '%s' не знайдена\n", group_name);
}

void list_groups(ProcessManager *manager) {
    if (manager->group_count == 0) {
        printf("Немає створених груп\n");
        return;
    }
    
    printf("\n=== Список груп процесів ===\n");
    printf("Кількість груп: %d\n\n", manager->group_count);
    
    for (int i = 0; i < manager->group_count; i++) {
        printf("Група %d: %s\n", i + 1, manager->groups[i].group_name);
        printf("  Кількість процесів: %d\n", manager->groups[i].count);
        
        if (manager->groups[i].count > 0) {
            printf("  PID процесів: ");
            for (int j = 0; j < manager->groups[i].count; j++) {
                printf("%d", manager->groups[i].pids[j]);
                if (j < manager->groups[i].count - 1) printf(", ");
            }
            printf("\n");
        } else {
            printf("  (група порожня)\n");
        }
        printf("\n");
    }
}

void kill_group(ProcessManager *manager, const char *group_name) {
    int group_index = -1;
    
    // Шукаємо групу
    for (int i = 0; i < manager->group_count; i++) {
        if (strcmp(manager->groups[i].group_name, group_name) == 0) {
            group_index = i;
            break;
        }
    }
    
    if (group_index == -1) {
        printf("Група '%s' не знайдена\n", group_name);
        return;
    }
    
    // Зупиняємо всі процеси в групі
    printf("Зупинка групи '%s'...\n", group_name);
    printf("Кількість процесів для зупинки: %d\n", manager->groups[group_index].count);
    
    for (int i = 0; i < manager->groups[group_index].count; i++) {
        printf("  - Зупинка процесу %d\n", manager->groups[group_index].pids[i]);
        kill_process(manager->groups[group_index].pids[i]);
    }
    
    // Видаляємо групу з менеджера
    for (int i = group_index; i < manager->group_count - 1; i++) {
        manager->groups[i] = manager->groups[i + 1];
    }
    manager->group_count--;
    
    save_groups(manager);
    printf("Група '%s' успішно зупинена та видалена\n", group_name);
}

void print_menu() {
    printf("\n================================\n");
    printf("   МЕНЕДЖЕР ГРУП ПРОЦЕСІВ\n");
    printf("================================\n");
    printf("1. Показати процеси в системі\n");
    printf("2. Створити нову групу\n");
    printf("3. Додати процес до групи\n");
    printf("4. Переглянути всі групи\n");
    printf("5. Зупинити групу процесів\n");
    printf("6. Вийти\n");
    printf("================================\n");
    printf("Ваш вибір: ");
}

int main() {
    printf("=== Запуск Process Manager ===\n");
    printf("Система: ");
    
#ifdef _WIN32
    printf("Windows\n");
#else
    printf("Linux (Docker)\n");
#endif
    
    ProcessManager manager;
    load_groups(&manager);
    
    int choice;
    char group_name[MAX_NAME_LEN];
    int pid;
    
    while (1) {
        print_menu();
        
        if (scanf("%d", &choice) != 1) {
            printf("Помилка вводу. Будь ласка, введіть число.\n");
            while (getchar() != '\n'); // Очищаємо буфер вводу
            continue;
        }
        
        // Очищаємо буфер після scanf
        while (getchar() != '\n');
        
        switch (choice) {
            case 1:
                list_processes();
                break;
                
            case 2:
                printf("Введіть назву нової групи: ");
                if (fgets(group_name, MAX_NAME_LEN, stdin)) {
                    group_name[strcspn(group_name, "\n")] = 0; // Видаляємо \n
                    if (strlen(group_name) > 0) {
                        create_group(&manager, group_name);
                    } else {
                        printf("Назва групи не може бути порожньою\n");
                    }
                }
                break;
                
            case 3:
                printf("Введіть назву групи: ");
                if (fgets(group_name, MAX_NAME_LEN, stdin)) {
                    group_name[strcspn(group_name, "\n")] = 0;
                    printf("Введіть PID процесу: ");
                    if (scanf("%d", &pid) == 1) {
                        add_to_group(&manager, group_name, pid);
                    } else {
                        printf("Невірний PID\n");
                    }
                    while (getchar() != '\n'); // Очищаємо буфер
                }
                break;
                
            case 4:
                list_groups(&manager);
                break;
                
            case 5:
                printf("Введіть назву групи для зупинки: ");
                if (fgets(group_name, MAX_NAME_LEN, stdin)) {
                    group_name[strcspn(group_name, "\n")] = 0;
                    kill_group(&manager, group_name);
                }
                break;
                
            case 6:
                save_groups(&manager);
                printf("Дані збережено. До побачення!\n");
                return 0;
                
            default:
                printf("Невірний вибір. Спробуйте ще раз.\n");
        }
    }
    
    return 0;
}