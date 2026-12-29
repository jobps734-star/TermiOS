#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h> // Для работы с _mkdir и _rmdir в Windows
#include <windows.h>

#define BASE_DIR "C:\\TermiOS"
#define CONFIG_FILE "C:\\TermiOS\\system.cfg"
#define ADMIN_PASSWORD "termiosadm"

// Структура для хранения настроек системы
typedef struct {
    char username[50];
    int is_installed;
    char version[10];
} SystemSettings;

SystemSettings sys;

// Функция сохранения настроек
void save_settings() {
    FILE *f = fopen(CONFIG_FILE, "wb");
    if (f) {
        fwrite(&sys, sizeof(SystemSettings), 1, f);
        fclose(f);
    }
}

// Функция загрузки настроек
void load_settings() {
    FILE *f = fopen(CONFIG_FILE, "rb");
    if (f) {
        fread(&sys, sizeof(SystemSettings), 1, f);
        fclose(f);
    } else {
        sys.is_installed = 0;
    }
}

// Инициализация системы (Установка)
void check_installation() {
    load_settings();

    if (!sys.is_installed) {
        printf("=========================================\n");
        printf("    TermiOS Installation Wizard          \n");
        printf("=========================================\n");
        printf("Installing system components to %s...\n", BASE_DIR);

        // Создаем корневую папку ОС
        if (_mkdir(BASE_DIR) == 0) {
            printf("[SUCCESS] Root directory created.\n");
        } else {
            printf("[INFO] Root directory already exists or requires Admin Rights.\n");
        }

        // Задаем базовые настройки
        strcpy(sys.username, "User");
        strcpy(sys.version, "1.0.0");
        sys.is_installed = 1;

        save_settings();

        printf("[SUCCESS] System files initialized successfully.\n");
        printf("Welcome to TermiOS! Restarting in 3 seconds...\n");
        Sleep(3000);
        system("cls");
    }
}

// ПРИЛОЖЕНИЕ: Калькулятор
void app_calculator() {
    system("cls");
    printf("=== TermiOS Calculator ===\n");
    printf("Type 'exit' to return to main menu.\n\n");

    char input[50];
    double num1, num2;
    char op;

    while (1) {
        printf("Calc> ");
        fflush(stdin);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Удаляем перенос строки

        if (strcmp(input, "exit") == 0) break;

        if (sscanf(input, "%lf %c %lf", &num1, &op, &num2) == 3) {
            switch (op) {
                case '+': printf("Result: %.2f\n", num1 + num2); break;
                case '-': printf("Result: %.2f\n", num1 - num2); break;
                case '*': printf("Result: %.2f\n", num1 * num2); break;
                case '/':
                    if (num2 != 0) printf("Result: %.2f\n", num1 / num2);
                    else printf("Error: Division by zero!\n");
                    break;
                default: printf("Unknown operator. Use +, -, *, /\n");
            }
        } else {
            printf("Invalid format. Example: 5 + 3\n");
        }
    }
}

// ПРИЛОЖЕНИЕ: Параметры (TermiSystem)
void app_settings() {
    int choice;
    while (1) {
        system("cls");
        printf("=== TermiSystem Settings ===\n");
        printf("Current User: %s\n", sys.username);
        printf("OS Version: %s\n", sys.version);
        printf("----------------------------\n");
        printf("1. Change Username\n");
        printf("2. Back to Main Menu\n");
        printf("Choose option: ");

        if (scanf("%d", &choice) != 1) {
            fflush(stdin);
            continue;
        }

        if (choice == 1) {
            printf("Enter new username: ");
            fflush(stdin);
            fgets(sys.username, sizeof(sys.username), stdin);
            sys.username[strcspn(sys.username, "\n")] = 0;
            save_settings(); // Сохраняем изменения в файл
            printf("Username updated dynamically!\n");
            Sleep(1000);
        } else if (choice == 2) {
            break;
        }
    }
}

// ПРИЛОЖЕНИЕ: Проводник (File Explorer)
void app_explorer() {
    char cmd[20];
    char arg[100];
    char input[150];

    while (1) {
        system("cls");
        printf("=== TermiOS File Explorer ===\n");
        printf("Current workspace: %s\n", BASE_DIR);
        printf("Commands: dir, mkdir <name>, deldir <name>, create <path\\file>, del <file>, exit\n");
        printf("--------------------------------------------------------------------------------\n");

        // Показываем файлы в папке
        printf("[ Files & Folders inside TermiOS ]:\n");
        char dir_cmd[150];
        sprintf(dir_cmd, "dir \"%s\" /B", BASE_DIR);
        system(dir_cmd);
        printf("--------------------------------------------------------------------------------\n");

        printf("Explorer> ");
        fflush(stdin);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;

        // Разделяем команду и аргумент
        arg[0] = '\0';
        int items = sscanf(input, "%s %[^\n]", cmd, arg);

        if (strcmp(cmd, "exit") == 0) {
            break;
        }
        else if (strcmp(cmd, "dir") == 0) {
            // Просто обновляет экран и заново рендерит файлы
            continue;
        }
        else if (strcmp(cmd, "mkdir") == 0 && items > 1) {
            char full_path[256];
            sprintf(full_path, "%s\\%s", BASE_DIR, arg);
            if (_mkdir(full_path) == 0) {
                printf("Directory '%s' created.\n", arg);
            } else {
                printf("Error creating directory.\n");
            }
            Sleep(1000);
        }
        else if (strcmp(cmd, "deldir") == 0 && items > 1) {
            char full_path[256];
            sprintf(full_path, "%s\\%s", BASE_DIR, arg);
            if (_rmdir(full_path) == 0) {
                printf("Directory '%s' deleted.\n", arg);
            } else {
                printf("Error deleting directory (it might not be empty or exist).\n");
            }
            Sleep(1000);
        }
        else if (strcmp(cmd, "del") == 0 && items > 1) {
            char full_path[256];
            sprintf(full_path, "%s\\%s", BASE_DIR, arg);
            if (remove(full_path) == 0) {
                printf("File '%s' deleted.\n", arg);
            } else {
                printf("Error deleting file.\n");
            }
            Sleep(1000);
        }
        else if (strcmp(cmd, "create") == 0 && items > 1) {
            char full_path[256];
            sprintf(full_path, "%s\\%s", BASE_DIR, arg);

            // Логика автоматического создания папок из пути (например, папка\файл.txt)
            char temp_path[256];
            strcpy(temp_path, full_path);
            char *last_slash = strrchr(temp_path, '\\');
            if (last_slash != NULL) {
                *last_slash = '\0'; // Отрезаем имя файла, оставляя только путь к подпапке

                // Создаем промежуточные директории с помощью системной команды mkdir
                char mkdir_cmd[300];
                sprintf(mkdir_cmd, "mkdir \"%s\" >nul 2>&1", temp_path);
                system(mkdir_cmd);
            }

            // Создаем сам файл
            FILE *f = fopen(full_path, "w");
            if (f) {
                fprintf(f, "TermiOS User File Data\n");
                fclose(f);
                printf("File '%s' created successfully.\n", arg);
            } else {
                printf("Error creating file path.\n");
            }
            Sleep(1200);
        } else {
            printf("Unknown command or missing arguments.\n");
            Sleep(1000);
        }
    }
}

// ПРИЛОЖЕНИЕ: Режим Админа
void app_admin() {
    system("cls");
    printf("=== Admin Mode Authentication ===\n");
    char password[50];
    printf("Enter Admin Password: ");
    fflush(stdin);
    scanf("%49s", password);

    if (strcmp(password, ADMIN_PASSWORD) == 0) {
        int admin_choice;
        while (1) {
            system("cls");
            printf("=== TERMINAL OS - ADMIN PANEL ===\n");
            printf("Status: Authenticated as Root Administrator\n");
            printf("------------------------------------------\n");
            printf("1. View Raw System Config File\n");
            printf("2. Force System Factory Reset\n");
            printf("3. Exit Admin Mode\n");
            printf("Choose action: ");

            if (scanf("%d", &admin_choice) != 1) {
                fflush(stdin);
                continue;
            }

            if (admin_choice == 1) {
                system("cls");
                printf("--- RAW CONFIG DATA ---\n");
                printf("Path: %s\n", CONFIG_FILE);
                printf("Username in Struct: %s\n", sys.username);
                printf("Installation State: %d\n", sys.is_installed);
                printf("OS Version: %s\n", sys.version);
                printf("-----------------------\n");
                printf("Press any key to return...");
                fflush(stdin);
                getchar();
            }
            else if (admin_choice == 2) {
                char del_cmd[150];
                sprintf(del_cmd, "del /Q \"%s\"", CONFIG_FILE);
                system(del_cmd);
                printf("\n[WARNING] Configuration deleted. System will lock and reinstall on next launch.\n");
                printf("Exiting TermiOS...\n");
                Sleep(2500);
                exit(0);
            }
            else if (admin_choice == 3) {
                break;
            }
        }
    } else {
        printf("[ACCESS DENIED] Incorrect password. Returning to main system shell.\n");
        Sleep(2000);
    }
}

// Главный цикл системы
// int main() {
//     // 1. Проверка и инициализация структуры папок
//     check_installation();
//
//     char choice[20];
//
//     while (1) {
//         system("cls");
//         printf("=========================================\n");
//         printf("  Welcome to TermiOS (Console OS V1.0)   \n");
//         printf("  Logged in as: %s                       \n", sys.username);
//         printf("=========================================\n");
//         printf(" Available Sub-Systems & Apps:           \n");
//         printf("  -> explorer   (File Manager)           \n");
//         printf("  -> calc       (Calculator)             \n");
//         printf("  -> settings   (TermiSystem Parameters) \n");
//         printf("  -> admin      (Root Admin Mode)        \n");
//         printf("  -> shutdown   (Close TermiOS)          \n");
//         printf("=========================================\n");
//
//         printf("%s@termios_sh$ ", sys.username);
//         fflush(stdin);
//         scanf("%19s", choice);
//
//         if (strcmp(choice, "explorer") == 0) {
//             app_explorer();
//         }
//         else if (strcmp(choice, "calc") == 0) {
//             app_calculator();
//         }
//         else if (strcmp(choice, "settings") == 0) {
//             app_settings();
//         }
//         else if (strcmp(choice, "admin") == 0) {
//             app_admin();
//         }
//         else if (strcmp(choice, "shutdown") == 0) {
//             printf("Shutting down TermiOS subsystems safely...\n");
//             Sleep(1000);
//             break;
//         } else {
//             printf("Unknown subsystem command. Try again.\n");
//             Sleep(1000);
//         }
//     }
//
//     return 0;
// }