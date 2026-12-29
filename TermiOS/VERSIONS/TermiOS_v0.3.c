#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>   // For _mkdir and _rmdir
#include <windows.h>  // For Win32 filesystem, Sleep, and Terminal manipulation
#include <time.h>     // For dynamic Calendar utilities and system timestamps

// System Core Directories and Sandbox Path Rules
#define SYSTEM_ROOT "C:\TermiOS"
#define VIRTUAL_DISK_ROOT "C:\TermiOS\Disk"
#define CONFIG_FILE "C:\TermiOS\system.cfg"
#define CALENDAR_FILE "C:\TermiOS\calendar.cfg"
#define BROWSER_DB_FILE "C:\TermiOS\termifind.cfg"
#define SYSTEM_LOG_FILE "C:\TermiOS\sys_logs.txt"
#define ADMIN_PASSWORD "termiosadm"

// Mock Specs
#define MAX_SITES 100
#define MAX_CALENDAR_EVENTS 150
#define MAX_PROCESSES 6

// Structures
typedef struct {
char username[50];
int is_installed;
char version[15];
char theme_color[5]; // Stores CMD color code (e.g., "0F", "0A")
} SystemSettings;

typedef struct {
char url[60];
char title[100];
char body[512];
} WebPage;

typedef struct {
int day;
int month;
int year;
char event_text[128];
} CalendarEvent;

typedef struct {
int pid;
char name[30];
char status[20];
int is_critical;
} MockProcess;

// Global Variables
SystemSettings sys;
char current_vdir[MAX_PATH] = ""; // Relative path to virtual disk root "C:\TermiOS\Disk"
WebPage browser_db[MAX_SITES];
int browser_site_count = 0;
CalendarEvent calendar_db[MAX_CALENDAR_EVENTS];
int calendar_event_count = 0;

// Logging Subsystem
void log_system(const char *message) {
FILE *f = fopen(SYSTEM_LOG_FILE, "a");
if (f) {
time_t t = time(NULL);
struct tm tm = *localtime(&t);
fprintf(f, "[%04d-%02d-%02d %02d:%02d:%02d] %s\n",
tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
tm.tm_hour, tm.tm_min, tm.tm_sec, message);
fclose(f);
}
}

// Data Persistence: System Configuration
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

// Data Persistence: TermiFind Database
void save_browser_db() {
FILE *f = fopen(BROWSER_DB_FILE, "wb");
if (f) {
fwrite(&browser_site_count, sizeof(int), 1, f);
fwrite(browser_db, sizeof(WebPage), browser_site_count, f);
fclose(f);
}
}

void load_browser_db() {
FILE *f = fopen(BROWSER_DB_FILE, "rb");
if (f) {
fread(&browser_site_count, sizeof(int), 1, f);
fread(browser_db, sizeof(WebPage), browser_site_count, f);
fclose(f);
} else {
browser_site_count = 0;
}
}

// Data Persistence: Calendar Events
void save_calendar_db() {
FILE *f = fopen(CALENDAR_FILE, "wb");
if (f) {
fwrite(&calendar_event_count, sizeof(int), 1, f);
fwrite(calendar_db, sizeof(CalendarEvent), calendar_event_count, f);
fclose(f);
}
}

void load_calendar_db() {
FILE *f = fopen(CALENDAR_FILE, "rb");
if (f) {
fread(&calendar_event_count, sizeof(int), 1, f);
fread(calendar_db, sizeof(CalendarEvent), calendar_event_count, f);
fclose(f);
} else {
calendar_event_count = 0;
}
}

// Setup and Installation Phase
void check_installation() {
load_settings();

if (!sys.is_installed) {
    printf("====================================================\n");
    printf("          TermiOS System Deployment Wizard          \n");
    printf("====================================================\n");
    printf("Setting up secure directories under C:\\TermiOS...\n");
    Sleep(800);

    // Core directory structure
    _mkdir(SYSTEM_ROOT);
    _mkdir(VIRTUAL_DISK_ROOT);

    // Creating User-Facing Directories inside Virtual Disk (V:)
    char v_path[MAX_PATH];
    sprintf(v_path, "%s\\System", VIRTUAL_DISK_ROOT);
    _mkdir(v_path);
    sprintf(v_path, "%s\\Desktop", VIRTUAL_DISK_ROOT);
    _mkdir(v_path);
    sprintf(v_path, "%s\\Documents", VIRTUAL_DISK_ROOT);
    _mkdir(v_path);
    sprintf(v_path, "%s\\Downloads", VIRTUAL_DISK_ROOT);
    _mkdir(v_path);

    // Standard System Initialization Settings
    strcpy(sys.username, "User");
    strcpy(sys.version, "2.0.0 Pro");
    strcpy(sys.theme_color, "0F"); // White text on black canvas
    sys.is_installed = 1;
    save_settings();

    // Feed standard mock websites to TermiFind DB
    browser_site_count = 4;
    strcpy(browser_db[0].url, "termios.net");
    strcpy(browser_db[0].title, "TermiOS official website");
    strcpy(browser_db[0].body, "Welcome to TermiOS!\nVersion 2.0.0 Pro features dynamic sandboxing and a virtual drive environment.\nYou are browsing using TermiFind secure mock protocol.");

    strcpy(browser_db[1].url, "google.com");
    strcpy(browser_db[1].title, "Google Search Engine");
    strcpy(browser_db[1].body, "Google Search Core\nTo look for files, use search query in search command: search [keyword]\nOver 10,000 index files available.");

    strcpy(browser_db[2].url, "wikipedia.org");
    strcpy(browser_db[2].title, "Wikipedia - The Free Encyclopedia");
    strcpy(browser_db[2].body, "Wikipedia knowledge base.\nC Language is a general-purpose, procedural computer programming language.\nDeveloped in 1972 by Dennis Ritchie at Bell Labs.");

    strcpy(browser_db[3].url, "github.com");
    strcpy(browser_db[3].title, "GitHub Repository System");
    strcpy(browser_db[3].body, "GitHub: Let's build from here.\nHosting TermiOS standard system project file repository and other custom libraries.");

    save_browser_db();

    // Write first system boot logs
    log_system("System files initialized successfully inside C:\\TermiOS.");
    log_system("Virtual Disk V:\\ standard directories configured.");
    log_system("TermiFind default index sites registered.");

    printf("[SUCCESS] Installation verified and completed.\n");
    printf("Launching OS shell in 2 seconds...\n");
    Sleep(2000);
    system("cls");
} else {
    // Appending theme setting on load
    char cmd[20];
    sprintf(cmd, "color %s", sys.theme_color);
    system(cmd);
    log_system("System loaded and user authenticated.");
}

// Always load dependencies databases
load_browser_db();
load_calendar_db();


}

// APPLICATION: TermiSystem Parameters
void app_settings() {
int choice;
while (1) {
system("cls");
printf("=========================================\n");
printf("         TermiSystem Settings            \n");
printf("=========================================\n");
printf(" Current Config State:\n");
printf("  - Active Profile: %s\n", sys.username);
printf("  - Build Kernel:   %s\n", sys.version);
printf("  - Hex Theme:      %s\n", sys.theme_color);
printf("-----------------------------------------\n");
printf(" 1. Modify User Name\n");
printf(" 2. Configure Theme Scheme\n");
printf(" 3. Return to Desktop Shell\n");
printf("-----------------------------------------\n");
printf("Action: ");

    if (scanf("%d", &choice) != 1) {
        fflush(stdin);
        continue;
    }

    if (choice == 1) {
        printf("\nEnter profile username: ");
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
        printf("\nChoose Terminal Theme Color:\n");
        printf(" 1. Standard (White on Black)\n");
        printf(" 2. Matrix (Light Green on Black)\n");
        printf(" 3. Cyberpunk (Aqua Cyan on Black)\n");
        printf(" 4. Solarized (Amber/Yellow on Black)\n");
        printf("Theme: ");
        int col_choice;
        scanf("%d", &col_choice);
        switch (col_choice) {
            case 1: strcpy(sys.theme_color, "0F"); break;
            case 2: strcpy(sys.theme_color, "0A"); break;
            case 3: strcpy(sys.theme_color, "0B"); break;
            case 4: strcpy(sys.theme_color, "06"); break;
            default: printf("Invalid choice, keeping default.\n"); break;
        }
        save_settings();
        char cmd[20];
        sprintf(cmd, "color %s", sys.theme_color);
        system(cmd);
        log_system("Terminal visual theme modified.");
    }
    else if (choice == 3) {
        break;
    }
}


}

// APPLICATION: TermiOS Calculator
void app_calculator() {
system("cls");
printf("=========================================\n");
printf("           TermiOS Calculator            \n");
printf("=========================================\n");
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

    if (sscanf(expr, "%lf %c %lf", &param1, &op, &param2) == 3) {
        switch (op) {
            case '+': printf("  Result: %.4f\n\n", param1 + param2); break;
            case '-': printf("  Result: %.4f\n\n", param1 - param2); break;
            case '*': printf("  Result: %.4f\n\n", param1 * param2); break;
            case '/':
                if (param2 != 0.0) {
                    printf("  Result: %.4f\n\n", param1 / param2);
                } else {
                    printf("  [ERROR] Divide by zero detected.\n\n");
                }
                break;
            default:
                printf("  [ERROR] Supported operators: +, -, *, /\n\n");
        }
    } else {
        printf("  [ERROR] Incorrect syntax. Structure: [number] [operator] [number]\n\n");
    }
}


}

// APPLICATION: TermiFind Database Browser
void app_termifind() {
char input[200];
char cmd[20];
char arg[150];

while (1) {
    system("cls");
    printf("================================================================================\n");
    printf("                        TermiFind Web Simulator v1.0                            \n");
    printf("================================================================================\n");
    printf(" Commands: list (all sites), go [url], search [query], add [url], exit          \n");
    printf("--------------------------------------------------------------------------------\n");

    printf("TermiFind> ");
    fflush(stdin);
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;

    arg[0] = '\0';
    int items = sscanf(input, "%s %[^\n]", cmd, arg);

    if (strcmp(cmd, "exit") == 0) {
        break;
    }
    else if (strcmp(cmd, "list") == 0) {
        printf("\n-- Registered Site Indexes --\n");
        for (int i = 0; i < browser_site_count; i++) {
            printf("  * http://%s - %s\n", browser_db[i].url, browser_db[i].title);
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
                system("cls");
                printf("URL: http://%s\n", browser_db[i].url);
                printf("Title: %s\n", browser_db[i].title);
                printf("------------------------------------------------------------\n\n");
                printf("%s\n\n", browser_db[i].body);
                printf("------------------------------------------------------------\n");
                printf("Press any key to exit webpage viewer...");
                fflush(stdin);
                getchar();
                break;
            }
        }
        if (!found) {
            printf("[404 ERROR] Web Domain not found in TermiFind index.\n");
            Sleep(1500);
        }
    }
    else if (strcmp(cmd, "search") == 0 && items > 1) {
        printf("\nSearching database for match query: '%s'...\n", arg);
        int match_count = 0;
        for (int i = 0; i < browser_site_count; i++) {
            if (strstr(browser_db[i].url, arg) || strstr(browser_db[i].title, arg) || strstr(browser_db[i].body, arg)) {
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
        if (browser_site_count >= MAX_SITES) {
            printf("[ERROR] Database registry is full.\n");
            Sleep(1500);
            continue;
        }

        // Collect info
        char check_url[60];
        strcpy(check_url, arg);

        // Check duplicates
        int dup = 0;
        for(int i = 0; i < browser_site_count; i++) {
            if(strcmp(browser_db[i].url, check_url) == 0) {
                dup = 1; break;
            }
        }
        if(dup) {
            printf("[ERROR] Domain registration already exists.\n");
            Sleep(1500);
            continue;
        }

        strcpy(browser_db[browser_site_count].url, check_url);

        printf("Enter page Title: ");
        fflush(stdin);
        fgets(browser_db[browser_site_count].title, sizeof(browser_db[browser_site_count].title), stdin);
        browser_db[browser_site_count].title[strcspn(browser_db[browser_site_count].title, "\n")] = 0;

        printf("Enter HTML/Text Body Content: ");
        fflush(stdin);
        fgets(browser_db[browser_site_count].body, sizeof(browser_db[browser_site_count].body), stdin);
        browser_db[browser_site_count].body[strcspn(browser_db[browser_site_count].body, "\n")] = 0;

        browser_site_count++;
        save_browser_db();

        char log_msg[100];
        sprintf(log_msg, "Registered new webpage index: %s", check_url);
        log_system(log_msg);

        printf("[SUCCESS] URL indexing saved.\n");
        Sleep(1500);
    }
    else {
        printf("[ERROR] Syntactical error or empty value.\n");
        Sleep(1000);
    }
}


}

// APPLICATION: TermiOS Interactive Calendar
void app_calendar() {
time_t raw_time = time(NULL);
struct tm *current_tm = localtime(&raw_time);

int act_month = current_tm->tm_mon + 1; // 1-12
int act_year = current_tm->tm_year + 1900;

char cmd[20];
char input[100];

while (1) {
    system("cls");
    printf("================================================================================\n");
    printf("                           TermiOS Calendar Shell                               \n");
    printf("================================================================================\n");
    printf(" Commands: prev, next, add [day] [event_text], list, clear, exit                \n");
    printf("--------------------------------------------------------------------------------\n");

    // Print Month Name Header
    const char *months[] = { "", "January", "February", "March", "April", "May", "June",
                             "July", "August", "September", "October", "November", "December" };
    printf("                        === %s %d ===\n\n", months[act_month], act_year);
    printf("     Su    Mo    Tu    We    Th    Fr    Sa\n");

    // Find weekday offset of the first day of month
    struct tm first_day = {0};
    first_day.tm_mday = 1;
    first_day.tm_mon = act_month - 1;
    first_day.tm_year = act_year - 1900;
    mktime(&first_day);

    int start_wday = first_day.tm_wday; // 0 = Sunday, 1 = Monday...

    // Calculate days in month
    int days_in_month = 31;
    if (act_month == 4 || act_month == 6 || act_month == 9 || act_month == 11) {
        days_in_month = 30;
    } else if (act_month == 2) {
        // Check leap year
        if ((act_year % 4 == 0 && act_year % 100 != 0) || (act_year % 400 == 0)) {
            days_in_month = 29;
        } else {
            days_in_month = 28;
        }
    }

    // Print initial offset spaces
    for (int i = 0; i < start_wday; i++) {
        printf("      ");
    }

    // Print days
    for (int day = 1; day <= days_in_month; day++) {
        // Highlight current physical day
        if (day == current_tm->tm_mday && act_month == (current_tm->tm_mon + 1) && act_year == (current_tm->tm_year + 1900)) {
            printf("   [%2d]", day);
        } else {
            // Check if this day has registered events
            int has_event = 0;
            for (int e = 0; e < calendar_event_count; e++) {
                if (calendar_db[e].day == day && calendar_db[e].month == act_month && calendar_db[e].year == act_year) {
                    has_event = 1;
                    break;
                }
            }
            if (has_event) {
                printf("    %2d*", day); // asterisk notes event
            } else {
                printf("    %2d ", day);
            }
        }

        if ((start_wday + day) % 7 == 0 || day == days_in_month) {
            printf("\n");
        }
    }
    printf("\n");

    // Display current month's events
    printf("-- Registered Events This Month (*):\n");
    int month_events = 0;
    for (int e = 0; e < calendar_event_count; e++) {
        if (calendar_db[e].month == act_month && calendar_db[e].year == act_year) {
            printf("  [%02d.%02d.%04d] - %s\n", calendar_db[e].day, calendar_db[e].month, calendar_db[e].year, calendar_db[e].event_text);
            month_events++;
        }
    }
    if (month_events == 0) {
        printf("  (No schedules plotted)\n");
    }
    printf("--------------------------------------------------------------------------------\n");

    printf("Calendar> ");
    fflush(stdin);
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;

    char event_text[128] = "";
    int target_day = 0;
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
    else if (strcmp(cmd, "add") == 0 && items >= 3) {
        if (target_day < 1 || target_day > days_in_month) {
            printf("[ERROR] Day out of range for this month.\n");
            Sleep(1000);
            continue;
        }
        if (calendar_event_count >= MAX_CALENDAR_EVENTS) {
            printf("[ERROR] Calendar database memory limit exceeded.\n");
            Sleep(1000);
            continue;
        }

        calendar_db[calendar_event_count].day = target_day;
        calendar_db[calendar_event_count].month = act_month;
        calendar_db[calendar_event_count].year = act_year;
        strcpy(calendar_db[calendar_event_count].event_text, event_text);

        calendar_event_count++;
        save_calendar_db();

        char log_msg[150];
        sprintf(log_msg, "Added Calendar Event: [%d-%d-%d] '%s'", target_day, act_month, act_year, event_text);
        log_system(log_msg);

        printf("[SAVED] Schedule plotted.\n");
        Sleep(1000);
    }
    else if (strcmp(cmd, "list") == 0) {
        system("cls");
        printf("--- ALL TERM_IOS SCHEDULES DATABASE ---\n\n");
        for (int e = 0; e < calendar_event_count; e++) {
            printf("  %02d. [%02d.%02d.%d] -> %s\n", e + 1, calendar_db[e].day, calendar_db[e].month, calendar_db[e].year, calendar_db[e].event_text);
        }
        if(calendar_event_count == 0) printf("  No stored schedules detected.\n");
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

// Helper: Secure Sandboxed File Explorer Directory Lister (Win32 API)
void list_virtual_directory(const char* full_path) {
char search_path[MAX_PATH];
sprintf(search_path, "%s\*", full_path);

WIN32_FIND_DATA find_data;
HANDLE hFind = FindFirstFile(search_path, &find_data);

if (hFind == INVALID_HANDLE_VALUE) {
    printf("  [Empty Folder or System Disk Fault]\n");
    return;
}

printf("  %-35s  %-12s  %-18s\n", "Resource Name", "Type", "Allocated Size (Bytes)");
printf("  -----------------------------------------------------------------------\n");
do {
    // Enforcing system directory confidentiality
    if (strcmp(find_data.cFileName, ".") == 0 || strcmp(find_data.cFileName, "..") == 0) {
        continue;
    }

    char type_str[15];
    char size_str[25] = "---";
    if (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
        strcpy(type_str, "<DIRECTORY>");
    } else {
        strcpy(type_str, "<FILE>");
        ULONGLONG size = ((ULONGLONG)find_data.nFileSizeHigh << 32) + find_data.nFileSizeLow;
        sprintf(size_str, "%llu B", size);
    }

    printf("  %-35s  %-12s  %-18s\n", find_data.cFileName, type_str, size_str);
} while (FindNextFile(hFind, &find_data) != 0);

FindClose(hFind);


}

// Helper: Handle Sandboxed Creation of nested directories + files safely
void create_nested_file(const char* base_path, const char* relative_filepath) {
char temp_path[MAX_PATH];
strcpy(temp_path, base_path);

char rel_copy[MAX_PATH];
strcpy(rel_copy, relative_filepath);

char* token = strtok(rel_copy, "\\");
char* next_token = NULL;

if (token != NULL) {
    next_token = strtok(NULL, "\\");
    while (next_token != NULL) {
        // Construct sub-directory level recursively
        strcat(temp_path, "\\");
        strcat(temp_path, token);
        _mkdir(temp_path); // Creates directory safely if it doesn't already exist

        token = next_token;
        next_token = strtok(NULL, "\\");
    }

    // Construct final file path target
    strcat(temp_path, "\\");
    strcat(temp_path, token);

    FILE* f = fopen(temp_path, "w");
    if (f) {
        fprintf(f, "--- TermiOS Sandboxed Document File ---\n");
        time_t t = time(NULL);
        fprintf(f, "Creation Standard: %s", ctime(&t));
        fprintf(f, "Assigned Owner:    %s\n", sys.username);
        fprintf(f, "--------------------------------------\n");
        fclose(f);

        char log_msg[300];
        sprintf(log_msg, "File successfully written inside virtual environment: %s", relative_filepath);
        log_system(log_msg);

        printf("[SUCCESS] Written nested resource structure to virtual drive.\n");
    } else {
        printf("[ERROR] Path location is unreachable or system volume error.\n");
    }
}


}

// APPLICATION: File Explorer (Complete Sandboxed Directory Isolation)
void app_explorer() {
char cmd[20];
char arg[150];
char input[200];

while (1) {
    system("cls");
    printf("================================================================================\n");
    printf("                            TermiOS Sandboxed Explorer                          \n");
    printf("================================================================================\n");
    printf(" Path: V:\\%s\n", current_vdir);
    printf(" Commands: dir, cd [folder], mkdir [name], deldir [name]\n");
    printf("           create [sub_path\\file.txt], del [file], view [file], exit\n");
    printf("--------------------------------------------------------------------------------\n");

    // Dynamically resolve physical path
    char physical_path[MAX_PATH];
    if (strlen(current_vdir) == 0) {
        sprintf(physical_path, "%s", VIRTUAL_DISK_ROOT);
    } else {
        sprintf(physical_path, "%s\\%s", VIRTUAL_DISK_ROOT, current_vdir);
    }

    list_virtual_directory(physical_path);
    printf("--------------------------------------------------------------------------------\n");

    printf("V:\\%s> ", current_vdir);
    fflush(stdin);
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;

    arg[0] = '\0';
    int items = sscanf(input, "%s %[^\n]", cmd, arg);

    if (strcmp(cmd, "exit") == 0) {
        break;
    }
    else if (strcmp(cmd, "dir") == 0) {
        continue;
    }
    else if (strcmp(cmd, "cd") == 0 && items > 1) {
        if (strcmp(arg, "..") == 0) {
            if (strlen(current_vdir) == 0) {
                printf("[BLOCKED] Access Denied: Already at sandbox root directory.\n");
                Sleep(1200);
            } else {
                char *last_slash = strrchr(current_vdir, '\\');
                if (last_slash != NULL) {
                    *last_slash = '\0';
                } else {
                    current_vdir[0] = '\0'; // Return to root
                }
            }
        } else {
            // Ensure traversal is sandboxed
            char check_path[MAX_PATH];
            if (strlen(current_vdir) == 0) {
                sprintf(check_path, "%s\\%s", VIRTUAL_DISK_ROOT, arg);
            } else {
                sprintf(check_path, "%s\\%s\\%s", VIRTUAL_DISK_ROOT, current_vdir, arg);
            }

            DWORD attr = GetFileAttributes(check_path);
            if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY)) {
                if (strlen(current_vdir) == 0) {
                    strcpy(current_vdir, arg);
                } else {
                    strcat(current_vdir, "\\");
                    strcat(current_vdir, arg);
                }
            } else {
                printf("[ERROR] Subfolder path not found inside sandbox.\n");
                Sleep(1200);
            }
        }
    }
    else if (strcmp(cmd, "mkdir") == 0 && items > 1) {
        char target_path[MAX_PATH];
        sprintf(target_path, "%s\\%s", physical_path, arg);
        if (_mkdir(target_path) == 0) {
            printf("[SUCCESS] Virtual directory folder built.\n");
        } else {
            printf("[ERROR] Subdirectory folder creation failed.\n");
        }
        Sleep(1000);
    }
    else if (strcmp(cmd, "deldir") == 0 && items > 1) {
        char target_path[MAX_PATH];
        sprintf(target_path, "%s\\%s", physical_path, arg);
        if (_rmdir(target_path) == 0) {
            printf("[SUCCESS] Virtual folder removed.\n");
        } else {
            printf("[ERROR] Cannot delete (ensure folder is empty and exists).\n");
        }
        Sleep(1200);
    }
    else if (strcmp(cmd, "del") == 0 && items > 1) {
        char target_path[MAX_PATH];
        sprintf(target_path, "%s\\%s", physical_path, arg);
        if (remove(target_path) == 0) {
            printf("[SUCCESS] Asset file deleted.\n");
        } else {
            printf("[ERROR] Resource target not found.\n");
        }
        Sleep(1000);
    }
    else if (strcmp(cmd, "create") == 0 && items > 1) {
        create_nested_file(physical_path, arg);
        Sleep(1200);
    }
    else if (strcmp(cmd, "view") == 0 && items > 1) {
        char target_path[MAX_PATH];
        sprintf(target_path, "%s\\%s", physical_path, arg);
        FILE *f = fopen(target_path, "r");
        if (f) {
            system("cls");
            printf("--- FILE: V:\\%s\\%s ---\n\n", current_vdir, arg);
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
            Sleep(1200);
        }
    }
    else {
        printf("[ERROR] Command syntax mismatch.\n");
        Sleep(1000);
    }
}


}

// Recursive size scanning metrics for Admin Panel System Audit
unsigned long long virtual_disk_bytes_sum = 0;
int virtual_disk_dirs_sum = 0;
int virtual_disk_files_sum = 0;

void run_recursive_disk_audit(const char* dir_path) {
char search_path[MAX_PATH];
sprintf(search_path, "%s\*", dir_path);

WIN32_FIND_DATA find_data;
HANDLE hFind = FindFirstFile(search_path, &find_data);

if (hFind == INVALID_HANDLE_VALUE) return;

do {
    if (strcmp(find_data.cFileName, ".") == 0 || strcmp(find_data.cFileName, "..") == 0) {
        continue;
    }

    char next_path[MAX_PATH];
    sprintf(next_path, "%s\\%s", dir_path, find_data.cFileName);

    if (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
        virtual_disk_dirs_sum++;
        run_recursive_disk_audit(next_path);
    } else {
        virtual_disk_files_sum++;
        ULONGLONG size = ((ULONGLONG)find_data.nFileSizeHigh << 32) + find_data.nFileSizeLow;
        virtual_disk_bytes_sum += size;
    }
} while (FindNextFile(hFind, &find_data) != 0);

FindClose(hFind);


}

// Simulated Kernel Panic (Blue Screen of Death / BSOD)
void trigger_kernel_crash() {
log_system("KERNEL PANIC TRIGGERED. FORCED REBOOT.");
system("color 1F"); // Blue background with bright white text
system("cls");
printf("\n");
printf(" A problem has been detected and TermiOS has been shut down to prevent damage\n");
printf(" to your virtual storage architecture.\n\n");
printf(" SYSTEM_BOOT_KERNEL_CRITICAL_FAILURE_PID1_TERMINATION\n\n");
printf(" If this is the first time you've seen this Stop error screen,\n");
printf(" restart your program execution. If this screen appears again, follow\n");
printf(" these standard maintenance guidelines:\n\n");
printf(" * Check for proper execution permissions under CLion.\n");
printf(" * Ensure database storage configurations have not been modified manually.\n");
printf(" * Run system verification diagnostics inside Admin Tools panel.\n\n");
printf(" Technical Information:\n\n");
printf(" *** STOP: 0x000000D1 (0x0000000C, 0x00000002, 0x00000000, 0xF7312AE4)\n\n");
printf(" Dumping administrative logs context...\n");
printf(" Process kernel.sys offline.\n");
printf(" Exiting system core shell.\n");
Sleep(6000);
exit(1);
}

// APPLICATION: Root Administrative Suite
void app_admin() {
system("cls");
printf("==================================================\n");
printf("        TermiOS Admin Authentication Gate         \n");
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

// Process Struct Initiation
MockProcess proc_list[MAX_PROCESSES];
proc_list[0] = (MockProcess){1, "kernel.sys", "RUNNING (CRITICAL)", 1};
proc_list[1] = (MockProcess){2, "winlogon.exe", "ACTIVE (CRITICAL)", 1};
proc_list[2] = (MockProcess){10, "explorer.exe", "ACTIVE", 0};
proc_list[3] = (MockProcess){11, "termifind.exe", "STANDBY", 0};
proc_list[4] = (MockProcess){12, "calendar.exe", "STANDBY", 0};
proc_list[5] = (MockProcess){22, "calc.exe", "STANDBY", 0};

int adm_choice;
while (1) {
    system("cls");
    printf("==================================================\n");
    printf("        ADMIN SECURITY PANEL - HIGH ROOT          \n");
    printf("==================================================\n");
    printf(" 1. Virtual Disk Storage Deep Audit\n");
    printf(" 2. Process Manager and Task Control (PS)\n");
    printf(" 3. Raw System Log Viewer (Chronological)\n");
    printf(" 4. Configuration Registry Key Editor\n");
    printf(" 5. Force Re-Installation on Next Launch\n");
    printf(" 6. Exit Admin Session\n");
    printf("--------------------------------------------------\n");
    printf("Admin Console> ");

    if (scanf("%d", &adm_choice) != 1) {
        fflush(stdin);
        continue;
    }

    if (adm_choice == 1) {
        system("cls");
        printf("--- Sandboxed Virtual Disk Audit ---\n\n");
        virtual_disk_bytes_sum = 0;
        virtual_disk_dirs_sum = 0;
        virtual_disk_files_sum = 0;

        run_recursive_disk_audit(VIRTUAL_DISK_ROOT);

        printf(" Root Mount Node Path: %s\n", VIRTUAL_DISK_ROOT);
        printf(" System Directory Volume: V:\\\n");
        printf("--------------------------------------------------\n");
        printf(" Stored Directories:  %d folders\n", virtual_disk_dirs_sum);
        printf(" Stored Content Files: %d resource objects\n", virtual_disk_files_sum);
        printf(" Occupied disk space:  %llu Bytes\n", virtual_disk_bytes_sum);
        printf(" Simulated Free Size:  %llu Bytes (Cap: 512 MB)\n", (512 * 1024 * 1024) - virtual_disk_bytes_sum);
        printf("--------------------------------------------------\n\n");
        printf("Press any key to return to dashboard...");
        fflush(stdin);
        getchar();
    }
    else if (adm_choice == 2) {
        while (1) {
            system("cls");
            printf("--- System Task and Process Controller ---\n\n");
            printf("  PID   %-20s %-22s %-12s\n", "Process", "Status", "Priority");
            printf("  ------------------------------------------------------------\n");
            for (int i = 0; i < MAX_PROCESSES; i++) {
                printf("  %03d   %-20s %-22s %-12s\n", proc_list[i].pid, proc_list[i].name,
                       proc_list[i].status, proc_list[i].is_critical ? "System Root" : "User App");
            }
            printf("\nOptions: Type PID number to force terminate (0 to return).\nCommand Line> ");
            int kill_target;
            scanf("%d", &kill_target);
            if (kill_target == 0) break;

            int found = 0;
            for (int i = 0; i < MAX_PROCESSES; i++) {
                if (proc_list[i].pid == kill_target) {
                    found = 1;
                    if (strcmp(proc_list[i].status, "TERMINATED") == 0) {
                        printf("Process is already offline.\n");
                        Sleep(1000);
                        break;
                    }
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
                        Sleep(1200);
                    }
                    break;
                }
            }
            if (!found) {
                printf("Process PID search yielded no active handles.\n");
                Sleep(1000);
            }
        }
    }
    else if (adm_choice == 3) {
        system("cls");
        printf("--- Chronological Log Viewer ---\n\n");
        FILE *f = fopen(SYSTEM_LOG_FILE, "r");
        if (f) {
            char log_line[256];
            int count = 0;
            while (fgets(log_line, sizeof(log_line), f)) {
                printf(" %s", log_line);
                count++;
            }
            fclose(f);
            if (count == 0) printf(" No security logging parsed.\n");
        } else {
            printf("[ERROR] Diagnostics security file access failure.\n");
        }
        printf("\nPress any key to exit logs stream...");
        fflush(stdin);
        getchar();
    }
    else if (adm_choice == 4) {
        system("cls");
        printf("--- Configuration Registry Key Editor ---\n\n");
        printf(" 1. Modify Registry Kernel Version Tag (Current: %s)\n", sys.version);
        printf(" 2. Modify Registry Target Login Username (Current: %s)\n", sys.username);
        printf("Option: ");
        int reg_opt;
        scanf("%d", &reg_opt);
        if (reg_opt == 1) {
            printf("Enter Kernel Name Version: ");
            fflush(stdin);
            fgets(sys.version, sizeof(sys.version), stdin);
            sys.version[strcspn(sys.version, "\n")] = 0;
            save_settings();
            log_system("Registry Key updated: SYSTEM.VERSION");
            printf("Configuration applied.\n");
            Sleep(1000);
        } else if (reg_opt == 2) {
            printf("Enter Target Username: ");
            fflush(stdin);
            fgets(sys.username, sizeof(sys.username), stdin);
            sys.username[strcspn(sys.username, "\n")] = 0;
            save_settings();
            log_system("Registry Key updated: SYSTEM.USERNAME");
            printf("Configuration applied.\n");
            Sleep(1000);
        }
    }
    else if (adm_choice == 5) {
        printf("\n[ALERT] Confirmed re-installation flag? (y/n): ");
        char reset_conf;
        fflush(stdin);
        scanf("%c", &reset_conf);
        if (reset_conf == 'y' || reset_conf == 'Y') {
            sys.is_installed = 0;
            save_settings();

            // Clear databases too
            remove(CALENDAR_FILE);
            remove(BROWSER_DB_FILE);

            log_system("Administrative Factory Reset Flag initialized. Operating system closed.");
            printf("\nConfiguration applied. Terminating TermiOS subsystem context...\n");
            Sleep(2000);
            exit(0);
        }
    }
    else if (adm_choice == 6) {
        log_system("Root Administrator signed out of root dashboard session.");
        break;
    }
}


}

// OS Main Entry Interface Shell
int main() {
    // Stage 1: File integrity verification and mount diagnostics
    check_installation();

    char selector[30];

    while (1) {
        system("cls");
        printf("=====================================================================\n");
        printf("  Welcome to TermiOS Desktop Terminal Shell (V2.0.0 Stable Pro)      \n");
        printf("  Logged on workspace: %s\n", sys.username);
        printf("=====================================================================\n");
        printf(" Built-In Diagnostic Utilities and Applications:                     \n");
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
        scanf("%29s", selector);

        if (strcmp(selector, "explorer") == 0) {
            app_explorer();
        }
        else if (strcmp(selector, "calc") == 0) {
            app_calculator();
        }
        else if (strcmp(selector, "termifind") == 0) {
            app_termifind();
        }
        else if (strcmp(selector, "calendar") == 0) {
            app_calendar();
        }
        else if (strcmp(selector, "settings") == 0) {
            app_settings();
        }
        else if (strcmp(selector, "admin") == 0) {
            app_admin();
        }
        else if (strcmp(selector, "shutdown") == 0) {
            printf("Syncing logs database cache securely...\n");
            log_system("TermiOS safely powered down by user.");
            Sleep(1200);
            break;
        } else {
            printf("[ERROR] Subsystem command target unrecognized.\n");
            Sleep(1000);
        }
    }

    return 0;
}