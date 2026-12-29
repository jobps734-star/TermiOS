#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>   // Для _mkdir и _rmdir под Windows
#include <windows.h>
#include <time.h>

#define BASE_DIR "C:\\TermiOS"
#define DISK_DIR "C:\\TermiOS\\Disk"
#define CONFIG_FILE "C:\\TermiOS\\system.cfg"
#define BROWSER_FILE "C:\\TermiOS\\termifind.cfg"
#define CALENDAR_FILE "C:\\TermiOS\\calendar.cfg"
#define LOG_FILE "C:\\TermiOS\\sys_logs.txt"
#define ADMIN_PASSWORD "termiosadm"

// Структуры данных
typedef struct {
    char username[50];
    int is_installed;
    char version[20];
    char theme_color[15]; // "standard", "matrix", "cyan", "solar"
} SystemSettings;

typedef struct {
    char url[100];
    char title[100];
    char body[500];
} WebPage;

typedef struct {
    int day;
    int month;
    int year;
    char event_text[150];
} CalendarEvent;

typedef struct {
    int pid;
    char name[30];
    char status[15];
    int is_critical;
} MockProcess;

// Глобальные переменные системы
SystemSettings sys;
char current_vdir[260] = "Root"; // Относительный путь внутри V:\ (Disk)

// База данных браузера TermiFind (до 20 сайтов)
WebPage browser_db[20];
int browser_site_count = 0;

// База данных Календаря (до 50 событий)
CalendarEvent calendar_db[50];
int calendar_event_count = 0;

// Вспомогательные системные счетчики диска
unsigned long long virtual_disk_bytes_sum = 0;
int virtual_disk_dirs_sum = 0;
int virtual_disk_files_sum = 0;

// Прототипы функций управления логами и файлами конфигураций
void log_system(const char *message) {
    FILE *f = fopen(LOG_FILE, "a");
    if (f) {
        time_t t = time(NULL);
        struct tm *tm_info = localtime(&t);
        char timestamp[30];
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm_info);
        fprintf(f, "[%s] %s\n", timestamp, message);
        fclose(f);
    }
}

void save_settings() {
    FILE *f = fopen(CONFIG_FILE, "wb");
    if (f) {
        fwrite(&sys, sizeof(SystemSettings), 1, f);
        fclose(f);
    }
}

void load_settings() {
    FILE *f = fopen(CONFIG_FILE, "rb");
    if (f) {
        fread(&sys, sizeof(SystemSettings), 1, f);
        fclose(f);
    } else {
        sys.is_installed = 0;
    }
}

void save_browser_db() {
    FILE *f = fopen(BROWSER_FILE, "wb");
    if (f) {
        fwrite(&browser_site_count, sizeof(int), 1, f);
        if (browser_site_count > 0) {
            fwrite(browser_db, sizeof(WebPage), browser_site_count, f);
        }
        fclose(f);
    }
}

void load_browser_db() {
    FILE *f = fopen(BROWSER_FILE, "rb");
    if (f) {
        if (fread(&browser_site_count, sizeof(int), 1, f) == 1) {
            if (browser_site_count > 0 && browser_site_count <= 20) {
                fread(browser_db, sizeof(WebPage), browser_site_count, f);
            } else {
                browser_site_count = 0;
            }
        }
        fclose(f);
    } else {
        // Дефолтные индексы при первой установке
        browser_site_count = 3;

        strcpy(browser_db[0].url, "google.com");
        strcpy(browser_db[0].title, "Google Search Engine");
        strcpy(browser_db[0].body, "Google Search Core. To look for files, use search command: search [keyword]");

        strcpy(browser_db[1].url, "wikipedia.org");
        strcpy(browser_db[1].title, "Wikipedia - The Free Encyclopedia");
        strcpy(browser_db[1].body, "Wikipedia knowledge base. C Language is a general-purpose, procedural computer programming language.");

        strcpy(browser_db[2].url, "github.com");
        strcpy(browser_db[2].title, "GitHub Repository System");
        strcpy(browser_db[2].body, "GitHub: Let's build from here. Hosting TermiOS system projects and other custom libraries.");

        save_browser_db();
    }
}

void save_calendar_db() {
    FILE *f = fopen(CALENDAR_FILE, "wb");
    if (f) {
        fwrite(&calendar_event_count, sizeof(int), 1, f);
        if (calendar_event_count > 0) {
            fwrite(calendar_db, sizeof(CalendarEvent), calendar_event_count, f);
        }
        fclose(f);
    }
}

void load_calendar_db() {
    FILE *f = fopen(CALENDAR_FILE, "rb");
    if (f) {
        if (fread(&calendar_event_count, sizeof(int), 1, f) == 1) {
            if (calendar_event_count > 0 && calendar_event_count <= 50) {
                fread(calendar_db, sizeof(CalendarEvent), calendar_event_count, f);
            } else {
                calendar_event_count = 0;
            }
        }
        fclose(f);
    } else {
        calendar_event_count = 0;
    }
}

// 1. Инициализация и установка системы (Deploy Wizard)
void check_installation() {
    load_settings();

    if (!sys.is_installed) {
        printf("====================================================\n");
        printf("             TermiOS System Deployment Wizard        \n");
        printf("   Setting up secure directories under C:\\TermiOS...\n");
        printf("====================================================\n");
        Sleep(1000);

        _mkdir(BASE_DIR);
        _mkdir(DISK_DIR);

        // Создаем виртуальную структуру папок (System, Desktop, Documents, Downloads)
        char sub_dir[260];
        sprintf(sub_dir, "%s\\System", DISK_DIR); _mkdir(sub_dir);
        sprintf(sub_dir, "%s\\Desktop", DISK_DIR); _mkdir(sub_dir);
        sprintf(sub_dir, "%s\\Documents", DISK_DIR); _mkdir(sub_dir);
        sprintf(sub_dir, "%s\\Downloads", DISK_DIR); _mkdir(sub_dir);

        // Базовые параметры реестра ОС
        strcpy(sys.username, "Administrator");
        sys.is_installed = 1;
        strcpy(sys.version, "2.0.0 Stable Pro");
        strcpy(sys.theme_color, "standard");

        save_settings();

        // Принудительно генерируем базы данных по умолчанию
        load_browser_db();
        load_calendar_db();

        log_system("System files initialized successfully inside C:\\TermiOS.");
        log_system("Virtual Disk V:\\ standard directories configured.");
        log_system("TermiFind default index sites registered.");
        log_system("[SUCCESS] Installation verified and completed.");

        printf("\nInstallation completed successfully!\n");
        printf("Launching OS shell in 2 seconds...\n");
        Sleep(2000);
        system("cls");
    } else {
        // Подгружаем БД при обычном запуске
        load_browser_db();
        load_calendar_db();
    }

    // Применение выбранной цветовой схемы
    if (strcmp(sys.theme_color, "matrix") == 0) {
        system("color 0A");
    } else if (strcmp(sys.theme_color, "cyan") == 0) {
        system("color 0B");
    } else if (strcmp(sys.theme_color, "solar") == 0) {
        system("color 0E");
    } else {
        system("color 07");
    }

    log_system("System loaded and user authenticated.");
}

// ПРИЛОЖЕНИЕ: Параметры (TermiSystem Settings)
void app_settings() {
    int choice;
    while (1) {
        system("cls");
        printf("=== TermiSystem Settings ===\n\n");
        printf("Current Config State:\n");
        printf(" - Active Profile: %s\n", sys.username);
        printf(" - Build Kernel:   %s\n", sys.version);
        printf(" - Hex Theme:      %s\n", sys.theme_color);
        printf("-----------------------------------------\n");
        printf("1. Modify User Name\n");
        printf("2. Configure Theme Scheme\n");
        printf("3. Return to Desktop Shell\n\n");
        printf("Action: ");

        if (scanf("%d", &choice) != 1) {
            fflush(stdin);
            continue;
        }

        if (choice == 1) {
            printf("Enter profile username: ");
            fflush(stdin);
            fgets(sys.username, sizeof(sys.username), stdin);
            sys.username[strcspn(sys.username, "\n")] = 0;
            save_settings();
            char log_msg[100];
            sprintf(log_msg, "Username changed to %s", sys.username);
            log_system(log_msg);
            printf("[SAVED] Settings updated!\n");
            Sleep(1000);
        }
        else if (choice == 2) {
            int col_choice;
            printf("\nChoose Terminal Theme Color:\n");
            printf(" 1. Standard (White on Black)\n");
            printf(" 2. Matrix (Light Green on Black)\n");
            printf(" 3. Cyberpunk (Aqua Cyan on Black)\n");
            printf(" 4. Solarized (Amber/Yellow on Black)\n");
            printf("Theme: ");
            fflush(stdin);
            if (scanf("%d", &col_choice) == 1) {
                if (col_choice == 1) {
                    strcpy(sys.theme_color, "standard");
                    system("color 07");
                } else if (col_choice == 2) {
                    strcpy(sys.theme_color, "matrix");
                    system("color 0A");
                } else if (col_choice == 3) {
                    strcpy(sys.theme_color, "cyan");
                    system("color 0B");
                } else if (col_choice == 4) {
                    strcpy(sys.theme_color, "solar");
                    system("color 0E");
                } else {
                    printf("Invalid choice, keeping default.\n");
                    Sleep(1000);
                }
                save_settings();
                log_system("Terminal visual theme modified.");
            }
        }
        else if (choice == 3) {
            break;
        }
    }
}

// ПРИЛОЖЕНИЕ: Калькулятор
void app_calculator() {
    system("cls");
    printf("=== TermiOS Calculator ===\n");
    printf("Write equations in standard format (e.g., 10 + 20)\n");
    printf("Type 'exit' to terminate standard calculator app.\n\n");

    char expr[100];
    double param1, param2;
    char op;

    while (1) {
        printf("calc_sh> ");
        fflush(stdin);
        fgets(expr, sizeof(expr), stdin);
        expr[strcspn(expr, "\n")] = 0;

        if (strcmp(expr, "exit") == 0) break;

        // Исправлено считывание данных, чтобы исключить Access Violation
        if (sscanf(expr, "%lf %c %lf", &param1, &op, &param2) == 3) {
            switch (op) {
                case '+': printf("Result: %.4f\n", param1 + param2); break;
                case '-': printf("Result: %.4f\n", param1 - param2); break;
                case '*': printf("Result: %.4f\n", param1 * param2); break;
                case '/':
                    if (param2 != 0.0) {
                        printf("Result: %.4f\n", param1 / param2);
                    } else {
                        printf("[ERROR] Divide by zero detected.\n");
                    }
                    break;
                default:
                    printf("[ERROR] Supported operators: +, -, *, /\n");
            }
        } else {
            printf("[ERROR] Incorrect syntax. Structure: [number] [operator] [number]\n");
        }
    }
}

// ПРИЛОЖЕНИЕ: Браузер TermiFind (БД-ориентированный)
void app_termifind() {
    char input[150];
    char cmd[20];
    char arg[100];

    while (1) {
        system("cls");
        printf("================================================================================\n");
        printf("                               TermiFind Web Simulator v1.0                     \n");
        printf("        Commands: list (all sites), go [url], search [query], add [url], exit   \n");
        printf("--------------------------------------------------------------------------------\n");
        printf("TermiFind> ");
        fflush(stdin);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;

        cmd[0] = '\0';
        arg[0] = '\0';
        int items = sscanf(input, "%s %[^\n]", cmd, arg);

        if (strcmp(cmd, "exit") == 0) {
            break;
        }
        else if (strcmp(cmd, "list") == 0) {
            printf("\n-- Registered Site Indexes --\n");
            for (int i = 0; i < browser_site_count; i++) {
                printf(" * http://%s - %s\n", browser_db[i].url, browser_db[i].title);
            }
            printf("\nPress any key to clear window...");
            fflush(stdin);
            getchar();
        }
        else if (strcmp(cmd, "go") == 0 && items > 1) {
            int found = 0;
            for (int i = 0; i < browser_site_count; i++) {
                if (strcmp(browser_db[i].url, arg) == 0) {
                    found = 1;
                    printf("\nURL: http://%s\n", browser_db[i].url);
                    printf("Title: %s\n", browser_db[i].title);
                    printf("------------------------------------------------------------\n\n");
                    printf("%s\n\n", browser_db[i].body);
                    printf("------------------------------------------------------------\n");
                    break;
                }
            }
            if (!found) {
                printf("[404 ERROR] Web Domain not found in TermiFind index.\n");
            }
            printf("Press any key to exit webpage viewer...");
            fflush(stdin);
            getchar();
        }
        else if (strcmp(cmd, "search") == 0 && items > 1) {
            printf("\nSearching database for match query: '%s'...\n", arg);
            int match_count = 0;
            for (int i = 0; i < browser_site_count; i++) {
                if (strstr(browser_db[i].title, arg) != NULL || strstr(browser_db[i].body, arg) != NULL) {
                    printf("  - http://%s [%s]\n", browser_db[i].url, browser_db[i].title);
                    match_count++;
                }
            }
            if (match_count == 0) {
                printf("No database files matched your search parameters.\n");
            }
            printf("\nPress any key to continue...");
            fflush(stdin);
            getchar();
        }
        else if (strcmp(cmd, "add") == 0 && items > 1) {
            if (browser_site_count >= 20) {
                printf("[ERROR] Database registry is full.\n");
                Sleep(1500);
                continue;
            }
            int dup = 0;
            for (int i = 0; i < browser_site_count; i++) {
                if (strcmp(browser_db[i].url, arg) == 0) {
                    dup = 1;
                    break;
                }
            }
            if (dup) {
                printf("[ERROR] Domain registration already exists.\n");
                Sleep(1500);
                continue;
            }

            // Заполнение нового домена
            strcpy(browser_db[browser_site_count].url, arg);

            printf("Enter page Title: ");
            fflush(stdin);
            fgets(browser_db[browser_site_count].title, 100, stdin);
            browser_db[browser_site_count].title[strcspn(browser_db[browser_site_count].title, "\n")] = 0;

            printf("Enter HTML/Text Body Content: ");
            fflush(stdin);
            fgets(browser_db[browser_site_count].body, 500, stdin);
            browser_db[browser_site_count].body[strcspn(browser_db[browser_site_count].body, "\n")] = 0;

            browser_site_count++;
            save_browser_db();

            char log_msg[150];
            sprintf(log_msg, "Registered new webpage index: %s", arg);
            log_system(log_msg);

            printf("[SUCCESS] URL indexing saved.\n");
            Sleep(1500);
        } else {
            printf("[ERROR] Syntactical error or empty value.\n");
            Sleep(1500);
        }
    }
}

// ПРИЛОЖЕНИЕ: Календарь
void app_calendar() {
    time_t raw_time = time(NULL);
    struct tm *current_tm = localtime(&raw_time);

    int act_month = current_tm->tm_mon + 1; // 1-12
    int act_year = current_tm->tm_year + 1900;

    char cmd[20];
    char input[150];

    const char *months[] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };

    while (1) {
        system("cls");
        printf("======================================================================\n");
        printf("                               TermiOS Calendar Shell                 \n");
        printf("        Commands: prev, next, add [day] [event_text], list, clear, exit\n");
        printf("======================================================================\n");
        printf("                                === %s %d ===\n\n", months[act_month - 1], act_year);
        printf("      Su    Mo    Tu    We    Th    Fr    Sa\n");

        // Математика вычисления первого дня недели в месяце
        struct tm first_day = {0};
        first_day.tm_mday = 1;
        first_day.tm_mon = act_month - 1;
        first_day.tm_year = act_year - 1900;
        mktime(&first_day);
        int start_wday = first_day.tm_wday; // 0 (Su) - 6 (Sa)

        // Сколько дней в месяце
        int days_in_month = 31;
        if (act_month == 4 || act_month == 6 || act_month == 9 || act_month == 11) {
            days_in_month = 30;
        } else if (act_month == 2) {
            int is_leap = (act_year % 4 == 0 && act_year % 100 != 0) || (act_year % 400 == 0);
            days_in_month = is_leap ? 29 : 28;
        }

        // Печать пробелов до начала первого дня
        for (int i = 0; i < start_wday; i++) {
            printf("      ");
        }

        // Рендеринг сетки календаря
        for (int day = 1; day <= days_in_month; day++) {
            int has_event = 0;
            for (int e = 0; e < calendar_event_count; e++) {
                if (calendar_db[e].day == day && calendar_db[e].month == act_month && calendar_db[e].year == act_year) {
                    has_event = 1;
                    break;
                }
            }

            // Если текущий день запущенной ОС совпадает - выделим его в квадратные скобки
            if (day == current_tm->tm_mday && act_month == (current_tm->tm_mon + 1) && act_year == (current_tm->tm_year + 1900)) {
                if (has_event) printf(" [%2d*]", day);
                else printf(" [%2d] ", day);
            } else {
                if (has_event) printf("  %2d* ", day);
                else printf("  %2d  ", day);
            }

            if ((day + start_wday) % 7 == 0 || day == days_in_month) {
                printf("\n");
            }
        }

        // Список событий на выбранный текущий месяц
        printf("\n-- Registered Events This Month (*):\n");
        int month_events = 0;
        for (int i = 0; i < calendar_event_count; i++) {
            if (calendar_db[i].month == act_month && calendar_db[i].year == act_year) {
                printf("  [%02d.%02d.%04d] - %s\n", calendar_db[i].day, calendar_db[i].month, calendar_db[i].year, calendar_db[i].event_text);
                month_events++;
            }
        }
        if (month_events == 0) {
            printf("  (No schedules plotted)\n");
        }
        printf("----------------------------------------------------------------------\n");

        printf("Calendar> ");
        fflush(stdin);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;

        cmd[0] = '\0';
        int target_day = 0;
        char event_text[150];
        event_text[0] = '\0';

        // Исправлено разложение аргументов для безопасного парсинга
        int items = sscanf(input, "%s %d %[^\n]", cmd, &target_day, event_text);

        if (strcmp(cmd, "exit") == 0) {
            break;
        }
        else if (strcmp(cmd, "next") == 0) {
            act_month++;
            if (act_month > 12) {
                act_month = 1;
                act_year++;
            }
        }
        else if (strcmp(cmd, "prev") == 0) {
            act_month--;
            if (act_month < 1) {
                act_month = 12;
                act_year--;
            }
        }
        else if (strcmp(cmd, "add") == 0 && items > 2) {
            if (target_day < 1 || target_day > days_in_month) {
                printf("[ERROR] Day out of range for this month.\n");
                Sleep(1500);
                continue;
            }
            if (calendar_event_count >= 50) {
                printf("[ERROR] Calendar database memory limit exceeded.\n");
                Sleep(1500);
                continue;
            }

            calendar_db[calendar_event_count].day = target_day;
            calendar_db[calendar_event_count].month = act_month;
            calendar_db[calendar_event_count].year = act_year;
            strcpy(calendar_db[calendar_event_count].event_text, event_text);

            calendar_event_count++;
            save_calendar_db();

            char log_msg[200];
            sprintf(log_msg, "Added Calendar Event: [%d-%d-%d] '%s'", target_day, act_month, act_year, event_text);
            log_system(log_msg);

            printf("[SAVED] Schedule plotted.\n");
            Sleep(1000);
        }
        else if (strcmp(cmd, "list") == 0) {
            system("cls");
            printf("--- ALL TERM_IOS SCHEDULES DATABASE ---\n\n");
            for (int i = 0; i < calendar_event_count; i++) {
                printf("  %02d. [%02d.%02d.%d] -> %s\n", i+1, calendar_db[i].day, calendar_db[i].month, calendar_db[i].year, calendar_db[i].event_text);
            }
            if (calendar_event_count == 0) {
                printf("  No stored schedules detected.\n");
            }
            printf("\nPress any key to close database list...");
            fflush(stdin);
            getchar();
        }
        else if (strcmp(cmd, "clear") == 0) {
            calendar_event_count = 0;
            save_calendar_db();
            log_system("Wiped local calendar scheduler database.");
            printf("Database wiped clean.\n");
            Sleep(1000);
        }
    }
}

// 2. Вспомогательная функция отрисовки дерева диска (Рекурсивная)
void list_virtual_directory(const char *dir_path, int indent_level) {
    char search_path[260];
    sprintf(search_path, "%s\\*", dir_path);

    WIN32_FIND_DATAA find_data;
    HANDLE hFind = FindFirstFileA(search_path, &find_data);

    if (hFind == INVALID_HANDLE_VALUE) {
        printf("[Empty Folder or System Disk Fault]\n");
        return;
    }

    do {
        // Пропускаем дефолтные ссылки на текущую и родительскую директории
        if (strcmp(find_data.cFileName, ".") == 0 || strcmp(find_data.cFileName, "..") == 0) {
            continue;
        }

        // Формируем отступы для красивой иерархии
        for (int i = 0; i < indent_level; i++) {
            printf("  | ");
        }

        if (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            printf("+-- [%s] <DIR>\n", find_data.cFileName);

            // Заходим рекурсивно глубже во вложенную папку
            char next_path[260];
            sprintf(next_path, "%s\\%s", dir_path, find_data.cFileName);
            list_virtual_directory(next_path, indent_level + 1);
        } else {
            unsigned long long size = ((unsigned long long)find_data.nFileSizeHigh << 32) | find_data.nFileSizeLow;
            printf("|-- %-35s  %llu B\n", find_data.cFileName, size);
        }

    } while (FindNextFileA(hFind, &find_data) != 0);

    FindClose(hFind);
}

// 3. Продвинутая логика создания пути и файлов (create folder\subfolder\file.txt)
int create_nested_file(const char *base_path, const char *relative_filepath) {
    char temp_path[260];
    char rel_copy[260];
    strcpy(rel_copy, relative_filepath);

    // Заменяем косые черты на единый стиль Windows
    for (int i = 0; rel_copy[i] != '\0'; i++) {
        if (rel_copy[i] == '/') rel_copy[i] = '\\';
    }

    // Разбиваем путь на папки по токену '\'
    char *token = strtok(rel_copy, "\\");
    char next_token[260];
    next_token[0] = '\0';

    sprintf(temp_path, "%s", base_path);

    while (token != NULL) {
        char *next = strtok(NULL, "\\");
        if (next != NULL) {
            // Текущий токен является папкой
            sprintf(temp_path, "%s\\%s", temp_path, token);
            _mkdir(temp_path); // Создаем если её нет
            token = next;
        } else {
            // Последний токен - это файл
            sprintf(temp_path, "%s\\%s", temp_path, token);
            break;
        }
    }

    // Создаем сам файл внутри структуры путей
    FILE *f = fopen(temp_path, "w");
    if (f) {
        fprintf(f, "--- TermiOS Sandboxed Document File ---\n");
        time_t t = time(NULL);
        fprintf(f, "Creation Standard: %s", ctime(&t));
        fprintf(f, "Assigned Owner:    %s\n", sys.username);
        fprintf(f, "--------------------------------------\n");
        fclose(f);
        return 1;
    }
    return 0;
}

// ПРИЛОЖЕНИЕ: Изолированный Проводник (Sandboxed Explorer)
void app_explorer() {
    char cmd[20];
    char arg[150];
    char input[180];

    while (1) {
        system("cls");
        printf("=== TermiOS Sandboxed Explorer ===\n");
        printf("Path: V:\\%s\n", current_vdir);
        printf("Commands: dir, cd [folder], mkdir [name], deldir [name]\n");
        printf("          create [sub_path\\file.txt], del [file], view [file], exit\n");
        printf("--------------------------------------------------------------------------------\n\n");

        printf("V:\\%s> ", current_vdir);
        fflush(stdin);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;

        cmd[0] = '\0';
        arg[0] = '\0';
        int items = sscanf(input, "%s %[^\n]", cmd, arg);

        if (strcmp(cmd, "exit") == 0) {
            break;
        }
        else if (strcmp(cmd, "dir") == 0) {
            printf("\n--- Recursive Directory Tree Map ---\n");
            char physical_path[260];
            if (strcmp(current_vdir, "Root") == 0) {
                sprintf(physical_path, "%s", DISK_DIR);
            } else {
                sprintf(physical_path, "%s\\%s", DISK_DIR, current_vdir);
            }
            list_virtual_directory(physical_path, 0);
            printf("\nPress any key to continue...");
            fflush(stdin);
            getchar();
        }
        else if (strcmp(cmd, "cd") == 0 && items > 1) {
            if (strcmp(arg, "..") == 0) {
                if (strcmp(current_vdir, "Root") == 0) {
                    printf("[BLOCKED] Access Denied: Already at sandbox root directory.\n");
                    Sleep(1500);
                } else {
                    // Переход назад в Root
                    strcpy(current_vdir, "Root");
                }
            } else {
                // Пытаемся перейти во внутреннюю папку
                char check_path[260];
                sprintf(check_path, "%s\\%s", DISK_DIR, arg);
                DWORD attr = GetFileAttributesA(check_path);
                if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY)) {
                    strcpy(current_vdir, arg);
                } else {
                    printf("[ERROR] Subfolder path not found inside sandbox.\n");
                    Sleep(1500);
                }
            }
        }
        else if (strcmp(cmd, "mkdir") == 0 && items > 1) {
            char physical_path[260];
            if (strcmp(current_vdir, "Root") == 0) {
                sprintf(physical_path, "%s\\%s", DISK_DIR, arg);
            } else {
                sprintf(physical_path, "%s\\%s\\%s", DISK_DIR, current_vdir, arg);
            }
            if (_mkdir(physical_path) == 0) {
                printf("[SUCCESS] Virtual directory folder built.\n");
            } else {
                printf("[ERROR] Subdirectory folder creation failed.\n");
            }
            Sleep(1000);
        }
        else if (strcmp(cmd, "deldir") == 0 && items > 1) {
            char physical_path[260];
            if (strcmp(current_vdir, "Root") == 0) {
                sprintf(physical_path, "%s\\%s", DISK_DIR, arg);
            } else {
                sprintf(physical_path, "%s\\%s\\%s", DISK_DIR, current_vdir, arg);
            }
            if (_rmdir(physical_path) == 0) {
                printf("[SUCCESS] Virtual folder removed.\n");
            } else {
                printf("[ERROR] Cannot delete (ensure folder is empty and exists).\n");
            }
            Sleep(1200);
        }
        else if (strcmp(cmd, "del") == 0 && items > 1) {
            char physical_path[260];
            if (strcmp(current_vdir, "Root") == 0) {
                sprintf(physical_path, "%s\\%s", DISK_DIR, arg);
            } else {
                sprintf(physical_path, "%s\\%s\\%s", DISK_DIR, current_vdir, arg);
            }
            if (remove(physical_path) == 0) {
                printf("[SUCCESS] Asset file deleted.\n");
            } else {
                printf("[ERROR] Resource target not found.\n");
            }
            Sleep(1000);
        }
        else if (strcmp(cmd, "create") == 0 && items > 1) {
            char base_physical_path[260];
            if (strcmp(current_vdir, "Root") == 0) {
                sprintf(base_physical_path, "%s", DISK_DIR);
            } else {
                sprintf(base_physical_path, "%s\\%s", DISK_DIR, current_vdir);
            }

            if (create_nested_file(base_physical_path, arg)) {
                printf("[SUCCESS] Written nested resource structure to virtual drive.\n");
            } else {
                printf("[ERROR] Path location is unreachable or system volume error.\n");
            }
            Sleep(1200);
        }
        else if (strcmp(cmd, "view") == 0 && items > 1) {
            char physical_path[260];
            if (strcmp(current_vdir, "Root") == 0) {
                sprintf(physical_path, "%s\\%s", DISK_DIR, arg);
            } else {
                sprintf(physical_path, "%s\\%s\\%s", DISK_DIR, current_vdir, arg);
            }

            FILE *f = fopen(physical_path, "r");
            if (f) {
                system("cls");
                printf("--- FILE: V:\\%s --- \n\n", arg);
                char line[256];
                while (fgets(line, sizeof(line), f)) {
                    printf("%s", line);
                }
                fclose(f);
                printf("\n------------------------------------\n");
                printf("Press any key to close viewer...");
                fflush(stdin);
                getchar();
            } else {
                printf("[ERROR] File target cannot be read.\n");
                Sleep(1500);
            }
        } else {
            if (strlen(cmd) > 0) {
                printf("[ERROR] Command syntax mismatch.\n");
                Sleep(1000);
            }
        }
    }
}

// 4. Логика синего экрана смерти (BSOD) при критическом сбое ядра
void trigger_kernel_crash() {
    system("cls");
    system("color 1F"); // Синий фон, белый текст
    printf("A problem has been detected and TermiOS has been shut down to prevent damage\n");
    printf("to your virtual storage architecture.\n\n");
    printf("SYSTEM_BOOT_KERNEL_CRITICAL_FAILURE_PID1_TERMINATION\n\n");
    printf("If this is the first time you've seen this Stop error screen,\n");
    printf("restart your program execution. If this screen appears again, follow\n");
    printf("these standard maintenance guidelines:\n\n");
    printf("  * Check for proper execution permissions under CLion.\n");
    printf("  * Ensure database storage configurations have not been modified manually.\n");
    printf("  * Run system verification diagnostics inside Admin Tools panel.\n\n");
    printf("Technical Information:\n\n");
    printf("*** STOP: 0x000000D1 (0x0000000C, 0x00000002, 0x00000000, 0xF7312AE4)\n\n");
    printf("Dumping administrative logs context...\n");
    printf("Process kernel.sys offline.\n");
    printf("Exiting system core shell.\n");
    Sleep(5000);
    exit(1);
}

// Рекурсивный обсчёт занятого пространства для аудита Админа
void run_recursive_disk_audit(const char *dir_path) {
    char search_path[260];
    sprintf(search_path, "%s\\*", dir_path);

    WIN32_FIND_DATAA find_data;
    HANDLE hFind = FindFirstFileA(search_path, &find_data);

    if (hFind == INVALID_HANDLE_VALUE) return;

    do {
        if (strcmp(find_data.cFileName, ".") == 0 || strcmp(find_data.cFileName, "..") == 0) {
            continue;
        }

        if (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            virtual_disk_dirs_sum++;
            char next_path[260];
            sprintf(next_path, "%s\\%s", dir_path, find_data.cFileName);
            run_recursive_disk_audit(next_path);
        } else {
            virtual_disk_files_sum++;
            unsigned long long size = ((unsigned long long)find_data.nFileSizeHigh << 32) | find_data.nFileSizeLow;
            virtual_disk_bytes_sum += size;
        }
    } while (FindNextFileA(hFind, &find_data) != 0);

    FindClose(hFind);
}

// ПРИЛОЖЕНИЕ: Режим Администратора (Admin Mode)
void app_admin() {
    system("cls");
    printf("==================================================\n");
    printf("             TermiOS Admin Authentication Gate     \n");
    printf("==================================================\n");
    char pass_input[50];
    printf("Enter Protected Admin Password: ");
    fflush(stdin);
    scanf("%49s", pass_input);

    if (strcmp(pass_input, ADMIN_PASSWORD) != 0) {
        printf("\n[ACCESS DENIED] Decryption key mismatch. Logging unauthorized attempt.\n");
        log_system("WARNING: Unauthorized access attempt registered in security gate.");
        Sleep(2000);
        return;
    }

    log_system("Administrator successfully logged in via administrative terminal panel.");

    // Пакет псевдопроцессов для Менеджера процессов
    MockProcess proc_list[6];
    proc_list[0] = (MockProcess){1, "kernel.sys", "RUNNING (CRIT)", 1};
    proc_list[1] = (MockProcess){2, "winlogon.exe", "ACTIVE (CRIT)", 1};
    proc_list[2] = (MockProcess){3, "explorer.exe", "ACTIVE", 0};
    proc_list[3] = (MockProcess){4, "termifind.exe", "STANDBY", 0};
    proc_list[4] = (MockProcess){5, "calendar.exe", "ACTIVE", 0};
    proc_list[5] = (MockProcess){6, "calc.exe", "STANDBY", 0};

    int adm_choice;
    while (1) {
        system("cls");
        printf("=== ADMIN SECURITY PANEL - HIGH ROOT ===\n\n");
        printf("1. Virtual Disk Storage Deep Audit\n");
        printf("2. Process Manager and Task Control (PS)\n");
        printf("3. Raw System Log Viewer (Chronological)\n");
        printf("4. Configuration Registry Key Editor\n");
        printf("5. Force Re-Installation on Next Launch\n");
        printf("6. Exit Admin Session\n");
        printf("--------------------------------------------------\n");
        printf("Admin Console> ");

        fflush(stdin);
        if (scanf("%d", &adm_choice) != 1) {
            continue;
        }

        if (adm_choice == 1) {
            // Аудит диска
            system("cls");
            printf("--- Sandboxed Virtual Disk Audit ---\n\n");
            virtual_disk_bytes_sum = 0;
            virtual_disk_dirs_sum = 0;
            virtual_disk_files_sum = 0;

            run_recursive_disk_audit(DISK_DIR);

            printf("Root Mount Node Path: %s\n", DISK_DIR);
            printf("System Directory Volume: V:\\\n");
            printf("Stored Directories:  %d folders\n", virtual_disk_dirs_sum);
            printf("Stored Content Files: %d resource objects\n", virtual_disk_files_sum);
            printf("Occupied disk space:  %llu Bytes\n", virtual_disk_bytes_sum);
            printf("Simulated Free Size:  %llu Bytes (Cap: 512 MB)\n", (512ULL * 1024 * 1024) - virtual_disk_bytes_sum);
            printf("--------------------------------------------------\n\n");
            printf("Press any key to return to dashboard...");
            fflush(stdin);
            getchar();
        }
        else if (adm_choice == 2) {
            // Менеджер процессов
            int kill_target;
            while (1) {
                system("cls");
                printf("--- System Task and Process Controller ---\n\n");
                printf("PID   %-20s %-22s %-12s\n", "Process", "Priority Status", "Type");
                printf("------------------------------------------------------------\n");
                for (int i = 0; i < 6; i++) {
                    printf("%03d   %-20s %-22s %-12s\n",
                        proc_list[i].pid,
                        proc_list[i].name,
                        proc_list[i].status,
                        proc_list[i].is_critical ? "System Root" : "User App");
                }
                printf("\nOptions: Type PID number to force terminate (0 to return).\n");
                printf("Command Line> ");
                fflush(stdin);
                if (scanf("%d", &kill_target) != 1) continue;

                if (kill_target == 0) break;

                int found = 0;
                for (int i = 0; i < 6; i++) {
                    if (proc_list[i].pid == kill_target) {
                        found = 1;
                        if (strcmp(proc_list[i].status, "TERMINATED") == 0) {
                            printf("Process is already offline.\n");
                            Sleep(1000);
                        } else {
                            if (proc_list[i].is_critical) {
                                printf("[WARNING] Terminating a critical system routine forces a hardware fallback halt!\n");
                                printf("Triggering Kernel Blue Screen Halt Protocol in 2 seconds...\n");
                                Sleep(2000);
                                trigger_kernel_crash();
                            } else {
                                strcpy(proc_list[i].status, "TERMINATED");
                                char log_msg[100];
                                sprintf(log_msg, "Root Administrator terminated program: %s", proc_list[i].name);
                                log_system(log_msg);
                                printf("[SUCCESS] Process successfully forced offline.\n");
                                Sleep(1000);
                            }
                        }
                    }
                }
                if (!found) {
                    printf("Process PID search yielded no active handles.\n");
                    Sleep(1000);
                }
            }
        }
        else if (adm_choice == 3) {
            // Просмотр логов системы
            system("cls");
            printf("--- Chronological Log Viewer ---\n\n");
            FILE *f = fopen(LOG_FILE, "r");
            if (f) {
                char log_line[256];
                int count = 0;
                while (fgets(log_line, sizeof(log_line), f)) {
                    printf(" %s", log_line);
                    count++;
                }
                fclose(f);
                if (count == 0) {
                    printf("No security logging parsed.\n");
                }
            } else {
                printf("[ERROR] Diagnostics security file access failure.\n");
            }
            printf("\nPress any key to exit logs stream...");
            fflush(stdin);
            getchar();
        }
        else if (adm_choice == 4) {
            // Редактор конфигурации
            int reg_opt;
            system("cls");
            printf("--- Configuration Registry Key Editor ---\n\n");
            printf("1. Modify Registry Kernel Version Tag (Current: %s)\n", sys.version);
            printf("2. Modify Registry Target Login Username (Current: %s)\n", sys.username);
            printf("Option: ");
            fflush(stdin);
            if (scanf("%d", &reg_opt) == 1) {
                if (reg_opt == 1) {
                    printf("Enter Kernel Name Version: ");
                    fflush(stdin);
                    fgets(sys.version, sizeof(sys.version), stdin);
                    sys.version[strcspn(sys.version, "\n")] = 0;
                    save_settings();
                    printf("Registry Key updated: SYSTEM.VERSION\n");
                } else if (reg_opt == 2) {
                    printf("Enter Target Username: ");
                    fflush(stdin);
                    fgets(sys.username, sizeof(sys.username), stdin);
                    sys.username[strcspn(sys.username, "\n")] = 0;
                    save_settings();
                    printf("Registry Key updated: SYSTEM.USERNAME\n");
                }
                log_system("Configuration applied.");
                Sleep(1500);
            }
        }
        else if (adm_choice == 5) {
            // Сброс системы
            char reset_conf;
            printf("\n[ALERT] Confirmed re-installation flag? (y/n): ");
            fflush(stdin);
            scanf("%c", &reset_conf);
            if (reset_conf == 'y' || reset_conf == 'Y') {
                remove(CONFIG_FILE);
                remove(BROWSER_FILE);
                remove(CALENDAR_FILE);
                remove(LOG_FILE);
                printf("Administrative Factory Reset Flag initialized. Operating system closed.\n");
                Sleep(1500);
                exit(0);
            }
        }
        else if (adm_choice == 6) {
            log_system("Root Administrator signed out of root dashboard session.");
            break;
        }
    }
}

// Главный цикл запуска TermiOS
int main() {
    check_installation();

    char choice[30];

    while (1) {
        system("cls");
        printf("=====================================================================\n");
        printf("    Welcome to TermiOS Desktop Terminal Shell (V2.0.0 Stable Pro)    \n");
        printf("   Logged on workspace: %s\n", sys.username);
        printf("=====================================================================\n");
        printf(" Built-In Diagnostic Utilities and Applications:                    \n");
        printf("  -> explorer   (File Manager sandbox interface)                      \n");
        printf("  -> calc       (Calculator computing math application)              \n");
        printf("  -> termifind  (Persistent DB-backed simulated browser tool)        \n");
        printf("  -> calendar   (Monthly schedule monitoring tool)                   \n");
        printf("  -> settings   (TermiSystem visual modifications panel)             \n");
        printf("  -> admin      (Root secure system management deck)                 \n");
        printf("  -> shutdown   (Flush system modules and terminate execution)       \n");
        printf("=====================================================================\n");

        printf("%s@termios_kernel_v2$ ", sys.username);
        fflush(stdin);
        scanf("%29s", choice);

        if (strcmp(choice, "explorer") == 0) {
            app_explorer();
        }
        else if (strcmp(choice, "calc") == 0) {
            app_calculator();
        }
        else if (strcmp(choice, "termifind") == 0) {
            app_termifind();
        }
        else if (strcmp(choice, "calendar") == 0) {
            app_calendar();
        }
        else if (strcmp(choice, "settings") == 0) {
            app_settings();
        }
        else if (strcmp(choice, "admin") == 0) {
            app_admin();
        }
        else if (strcmp(choice, "shutdown") == 0) {
            printf("Syncing logs database cache securely...\n");
            log_system("TermiOS safely powered down by user.");
            Sleep(1500);
            break;
        } else {
            printf("[ERROR] Subsystem command target unrecognized.\n");
            Sleep(1000);
        }
    }

    return 0;
}
