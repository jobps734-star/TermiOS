#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>  // Required for _mkdir function on Windows

// TermiOS File System Path Definitions
#define BASE_DIR "C:\\TermiOS"
#define SYS_DIR "C:\\TermiOS\\System"
#define USER_DIR "C:\\TermiOS\\User"
#define CONFIG_FILE "C:\\TermiOS\\System\\settings.dat"

// Structure to hold system settings
typedef struct {
    char username[50];
} SystemSettings;

// Application function prototypes
void app_explorer();
void app_calculator();
void app_settings(SystemSettings *settings);

// System function prototypes
void check_and_install();
void load_settings(SystemSettings *settings);
void save_settings(SystemSettings *settings);

// int main() {
//     // Forces console to UTF-8 encoding for standard character compatibility
//     system("chcp 65001 > nul");
//
//     SystemSettings current_settings;
//
//     // Criterion 1: Check and install files on the first launch
//     check_and_install();
//
//     // Criterion 3: Load user preferences from the system file
//     load_settings(&current_settings);
//
//     char command[30];
//
//     // Main OS shell loop
//     while (1) {
//         printf("\n[%s @ TermiOS]:# ", current_settings.username);
//         if (scanf("%29s", command) == EOF) break;
//
//         if (strcmp(command, "explorer") == 0 || strcmp(command, "1") == 0) {
//             app_explorer();
//         }
//         else if (strcmp(command, "calc") == 0 || strcmp(command, "2") == 0) {
//             app_calculator();
//         }
//         else if (strcmp(command, "settings") == 0 || strcmp(command, "3") == 0) {
//             app_settings(&current_settings);
//         }
//         else if (strcmp(command, "help") == 0) {
//             printf("\n--- Available Applications ---\n");
//             printf("1. explorer - File Explorer\n");
//             printf("2. calc     - Calculator\n");
//             printf("3. settings - System Settings (TermiSystem)\n");
//             printf("exit        - Shutdown TermiOS\n");
//         }
//         else if (strcmp(command, "exit") == 0) {
//             printf("Shutting down TermiOS. Goodbye!\n");
//             break;
//         }
//         else {
//             printf("Command not found. Type 'help' for the list of applications.\n");
//         }
//     }
//
//     return 0;
// }

// --- SYSTEM MODULE ---

void check_and_install() {
    FILE *file = fopen(CONFIG_FILE, "r");
    if (file == NULL) {
        // If the settings file is missing, assume first launch and create the directory tree
        printf("[System] First launch detected. Initializing installation...\n");

        _mkdir(BASE_DIR);
        _mkdir(SYS_DIR);
        _mkdir(USER_DIR);

        // Generate default system settings
        file = fopen(CONFIG_FILE, "w");
        if (file != NULL) {
            fprintf(file, "User\n"); // Default username
            fclose(file);
        }
        printf("[System] Installation completed successfully in C:\\TermiOS!\n\n");
    } else {
        fclose(file);
        printf("[System] TermiOS system loaded successfully.\n");
    }
}

void load_settings(SystemSettings *settings) {
    FILE *file = fopen(CONFIG_FILE, "r");
    if (file != NULL) {
        if (fscanf(file, "%49s", settings->username) == EOF) {
            strcpy(settings->username, "User");
        }
        fclose(file);
    } else {
        strcpy(settings->username, "User");
    }
}

void save_settings(SystemSettings *settings) {
    FILE *file = fopen(CONFIG_FILE, "w");
    if (file != NULL) {
        fprintf(file, "%s\n", settings->username);
        fclose(file);
    }
}

// --- APPLICATIONS MODULE ---

// Criterion 2: File Explorer Application
void app_explorer() {
    char sub_cmd[20];
    char filename[50];
    char full_path[150];
    char content[256];

    printf("\n=== FILE EXPLORER (User Directory) ===\n");
    printf("Commands: list (show files), create (create file), read (read file), back (exit)\n");

    while (1) {
        printf("explorer> ");
        scanf("%19s", sub_cmd);

        if (strcmp(sub_cmd, "list") == 0) {
            printf("\n--- Contents of folder %s ---\n", USER_DIR);
            // Uses the Windows native shell command to pull file lists from our isolated folder
            char list_cmd[100];
            sprintf(list_cmd, "dir /B %s", USER_DIR);
            system(list_cmd);
            printf("-----------------------------------\n");
        }
        else if (strcmp(sub_cmd, "create") == 0) {
            printf("Enter filename (e.g., note.txt): ");
            scanf("%49s", filename);
            sprintf(full_path, "%s\\%s", USER_DIR, filename);

            printf("Enter text content (single line): ");
            getchar(); // Clears input buffer stream
            fgets(content, sizeof(content), stdin);

            FILE *f = fopen(full_path, "w");
            if (f != NULL) {
                fputs(content, f);
                fclose(f);
                printf("File successfully saved to the OS file system.\n");
            } else {
                printf("Error: Could not create file.\n");
            }
        }
        else if (strcmp(sub_cmd, "read") == 0) {
            printf("Enter filename to read: ");
            scanf("%49s", filename);
            sprintf(full_path, "%s\\%s", USER_DIR, filename);

            FILE *f = fopen(full_path, "r");
            if (f != NULL) {
                printf("\n--- Content of %s ---\n", filename);
                while (fgets(content, sizeof(content), f) != NULL) {
                    printf("%s", content);
                }
                printf("\n---------------------\n");
                fclose(f);
            } else {
                printf("Error: File not found.\n");
            }
        }
        else if (strcmp(sub_cmd, "back") == 0) {
            break;
        }
    }
}

// Criterion 2: Calculator Application
void app_calculator() {
    double a, b, result;
    char op;
    printf("\n=== CALCULATOR ===\n");
    printf("Enter an expression (e.g., 5 + 3) or type '0 x 0' to exit:\n");

    while (1) {
        printf("calc> ");
        if (scanf("%lf %c %lf", &a, &op, &b) != 3) {
            printf("Invalid input format.\n");
            fflush(stdin);
            continue;
        }

        if (op == 'x' || op == 'X') break;

        switch (op) {
            case '+': result = a + b; printf("Result: %.2f\n", result); break;
            case '-': result = a - b; printf("Result: %.2f\n", result); break;
            case '*': result = a * b; printf("Result: %.2f\n", result); break;
            case '/':
                if (b != 0) {
                    result = a / b;
                    printf("Result: %.2f\n", result);
                } else {
                    printf("Error: Division by zero!\n");
                }
                break;
            default: printf("Unknown operator '%c'. Please use +, -, *, or /\n", op);
        }
    }
}

// Criterion 2: Settings Application (TermiSystem)
void app_settings(SystemSettings *settings) {
    int choice;
    printf("\n=== SETTINGS (TermiSystem) ===\n");
    printf("Current username: %s\n", settings->username);
    printf("1. Change username\n");
    printf("2. Return to main menu\n");
    printf("Select an option: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Enter new username (no spaces): ");
        scanf("%49s", settings->username);

        // Criterion 3: Instantly update and write the system modification to disk
        save_settings(settings);
        printf("Settings successfully applied and saved to the environment.\n");
    }
}
