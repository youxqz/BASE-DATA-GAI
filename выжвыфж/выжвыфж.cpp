#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <windows.h>
#define MAX_CARS 100

struct Car {
    char brand[50];
    char color[20];
    char owner_name[60];
    char number[20];
    char mask[20];
};

struct Car cars[MAX_CARS];
int car_count = 0;

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void save_to_binary_file() {
    FILE* fp = fopen("cars1.bin", "wb");
    if (fp == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return;
    }
    fwrite(&car_count, sizeof(int), 1, fp);
    fwrite(cars, sizeof(struct Car), car_count, fp);

    fclose(fp);
    printf("Данные сохранены в бинарный файл\n");
}

void load_from_binary_file() {
    FILE* fp = fopen("cars1.bin", "rb");
    if (fp == NULL) {
        printf("Файл cars1.bin не найден. Создаётся новая база.\n");
        car_count = 0;
        return;
    }
    fread(&car_count, sizeof(int), 1, fp);

    if (car_count > MAX_CARS) {
        printf("Ошибка: файл содержит больше записей, чем может обработать программа\n");
        car_count = 0;
        fclose(fp);
        return;
    }
    fread(cars, sizeof(struct Car), car_count, fp);
    fclose(fp);
    printf("Загружено %d записей из бинарного файла cars1.bin\n", car_count);
}

void clear_all_cars() {
    if (car_count == 0) {
        printf("\n====== База данных уже пуста ======\n");
        return;
    }

    printf("\n====== ПРЕДУПРЕЖДЕНИЕ ======\n");
    printf("Вы собираетесь удалить ВСЕ записи из базы данных (%d записей).\n", car_count);
    printf("Это действие нельзя отменить!\n");
    printf("Вы уверены? (y/n): ");

    char confirm;
    scanf("%c", &confirm);
    clear_input_buffer();

    if (confirm == 'y' || confirm == 'Y') {
        for (int i = 0; i < car_count; i++) {
            memset(&cars[i], 0, sizeof(struct Car));
        }
        car_count = 0;
        printf("База данных успешно очищена!\n");
    }
    else {
        printf("Очистка отменена.\n");
    }
}


void extract_surname(const char* full_name, char* surname) {
    char temp[60];
    strcpy(temp, full_name);

    char* space = strchr(temp, ' ');
    if (space != NULL) {
        *space = '\0';
        strcpy(surname, temp);
    }
    else {
        strcpy(surname, full_name);
    }
}

void shaker_sort_by_surname() {
    if (car_count <= 1) {
        printf("Недостаточно записей для сортировки\n");
        return;
    }

    int left = 0;
    int right = car_count - 1;
    int swapped = 1;
    char surname1[60], surname2[60];

    printf("Начинаем челночную сортировку по фамилиям...\n");

    while (swapped && left < right) {
        swapped = 0;

        for (int i = left; i < right; i++) {
            extract_surname(cars[i].owner_name, surname1);
            extract_surname(cars[i + 1].owner_name, surname2);

            if (_stricmp(surname1, surname2) > 0) {
                struct Car temp = cars[i];
                cars[i] = cars[i + 1];
                cars[i + 1] = temp;
                swapped = 1;
            }
        }
        right--;

        if (!swapped) break;

        swapped = 0;

        for (int i = right; i > left; i--) {
            extract_surname(cars[i - 1].owner_name, surname1);
            extract_surname(cars[i].owner_name, surname2);

            if (_stricmp(surname1, surname2) > 0) {
                struct Car temp = cars[i - 1];
                cars[i - 1] = cars[i];
                cars[i] = temp;
                swapped = 1;
            }
        }
        left++;
    }

    printf("Сортировка по фамилиям владельцев успешно выполнена!\n");

    printf("\n========== РЕЗУЛЬТАТ СОРТИРОВКИ ==========\n");
    printf("%-4s | %-20s | %-15s | %-30s | %-15s\n",
        "№", "Марка", "Цвет", "Владелец", "Госномер");
    printf("--------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < car_count; i++) {
        char surname[60];
        extract_surname(cars[i].owner_name, surname);
        printf("%-4d | %-20s | %-15s | %-30s | %-15s | Фамилия: %s\n",
            i + 1,
            cars[i].brand,
            cars[i].color,
            cars[i].owner_name,
            cars[i].number,
            surname);
    }

    save_to_binary_file();
}
void SortSpiskom() {
    if (car_count == 0) {
        printf("База данных пуста\n");
        return;
    }
    typedef struct Node {
        int index;
        struct Node* next;
    } Node;

    Node* head = NULL;

    for (int i = car_count - 1; i >= 0; i--) {
        Node* new_node = (Node*)malloc(sizeof(Node));
        new_node -> index = i;
        new_node -> next = head;
        head = new_node;
    }
    int swapped;
    Node* ptr;
    Node* last = NULL;

    do {
        swapped = 0;
        ptr = head;

        while (ptr -> next != last) {
            char surname1[60], surname2[60];
            extract_surname(cars[ptr->index].owner_name, surname1);
            extract_surname(cars[ptr->next->index].owner_name, surname2);
            if (_stricmp(surname1, surname2) > 0) {
                int temp = ptr -> index;
                ptr -> index = ptr -> next -> index;
                ptr -> next -> index = temp;
                swapped = 1;
            }
            ptr = ptr -> next;
        }
        last = ptr;
    } while (swapped);
    printf("\n=== УПОРЯДОЧЕННЫЙ ЛИНЕЙНЫЙ СПИСОК ПО ФАМИЛИЯМ ===\n");
    ptr = head;
    int num = 1;
    while (ptr) {
        char surname[60];
        extract_surname(cars[ptr->index].owner_name, surname);
        printf("%d. %s - %s %s, владелец: %s (фамилия: %s)\n",
            num++, cars[ptr->index].brand, cars[ptr->index].color,
            cars[ptr->index].number, cars[ptr->index].owner_name, surname);
        ptr = ptr->next;
    }

    while (head) {
        Node* temp = head;
        head = head->next;
        free(temp);
    }
}


void view_all_cars() {
    if (car_count == 0) {
        printf("\n====== База данных пуста ======\n");
        return;
    }

    printf("\n==================== ПРОСМОТР ВСЕХ АВТОМОБИЛЕЙ ===================================================\n");
    printf("%-4s | %-20s | %-15s | %-30s | %-15s\n",
        "№", "Марка", "Цвет", "Владелец", "Госномер");
    printf("--------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < car_count; i++) {
        printf("%-4d | %-20s | %-15s | %-30s | %-15s\n",
            i + 1,
            cars[i].brand,
            cars[i].color,
            cars[i].owner_name,
            cars[i].number);
    }
    printf("==================================================================================================\n");
    printf("Всего записей: %d\n", car_count);
}

void add_car() {
    if (car_count >= MAX_CARS) {
        printf("База данных переполнена! Невозможно добавить новый автомобиль.\n");
        return;
    }

    printf("\n====== Добавление нового автомобиля ======\n");

    printf("Введите марку автомобиля: ");
    scanf("%49s", cars[car_count].brand);
    clear_input_buffer();

    printf("Введите цвет автомобиля: ");
    scanf("%19s", cars[car_count].color);
    clear_input_buffer();

    printf("Введите ФИО владельца: ");
    fgets(cars[car_count].owner_name, sizeof(cars[car_count].owner_name), stdin);
    cars[car_count].owner_name[strcspn(cars[car_count].owner_name, "\n")] = '\0';

    printf("Введите государственный номер: ");
    scanf("%19s", cars[car_count].number);
    clear_input_buffer();

    car_count++;
    printf("Автомобиль успешно добавлен в базу данных!\n");
    printf("Текущее количество записей: %d\n", car_count);

    save_to_binary_file();
}

void search_by_color_and_mark() {
    if (car_count == 0) {
        printf("База данных пуста\n");
        return;
    }

    char search_brand[50] = { 0 };
    char search_color[20] = { 0 };
    printf("\n====== Поиск по цвету и марке автомобиля ======\n");
    printf("Введите марку: ");
    scanf("%49s", search_brand);
    clear_input_buffer();
    printf("Введите цвет: ");
    scanf("%19s", search_color);
    clear_input_buffer();

    int found = 0;
    printf("\nРезультаты поиска:\n");
    printf("------------------------------------------------\n");

    for (int i = 0; i < car_count; i++) {
        if (_stricmp(cars[i].brand, search_brand) == 0 &&
            _stricmp(cars[i].color, search_color) == 0) {
            printf("Найден автомобиль: %s %s, владелец %s, номер: %s\n",
                cars[i].brand, cars[i].color, cars[i].owner_name, cars[i].number);
            found = 1;
        }
    }
    if (!found) {
        printf("Автомобили с маркой '%s' и цветом '%s' не найдены.\n",
            search_brand, search_color);
    }
}

void search_by_owner_name() {
    if (car_count == 0) {
        printf("База данных пуста!\n");
        return;
    }

    char search_name[60];
    printf("\n====== Поиск по ФИО владельца ======\n");
    printf("Введите ФИО владельца: ");
    fgets(search_name, sizeof(search_name), stdin);
    size_t len = strlen(search_name);
    if (len > 0 && search_name[len - 1] == '\n') {
        search_name[len - 1] = '\0';
    }
    for (int j = 0; search_name[j]; j++) {
        search_name[j] = tolower(search_name[j]);
    }
    int found = 0;
    printf("\nРезультаты поиска:\n");
    printf("------------------------------------------------\n");
    
    for (int i = 0; i < car_count; i++) {
        char temp_name[60];
        strcpy(temp_name, cars[i].owner_name);
        for (int j = 0; temp_name[j]; j++) {
            temp_name[j] = tolower(temp_name[j]);
        }
        if (strstr(temp_name, search_name) != NULL) {
            printf("Найден автомобиль: %s %s, владелец %s, номер: %s\n",
                cars[i].brand, cars[i].color, cars[i].owner_name, cars[i].number);
            found = 1;
        }
    }
    if (!found) {
        printf("Автомобилей с таким ФИО '%s' не найдено\n", search_name);
    }
}

void search_by_number() {
    if (car_count == 0) {
        printf("База данных пуста.\n");
        return;
    }

    char search_number[20];
    printf("\n====== Поиск по гос.номеру автомобиля ======\n");
    printf("Введите номер автомобиля: ");
    scanf_s("%19s", search_number);
    clear_input_buffer();

    int found = 0;
    printf("\nРезультаты поиска:\n");
    printf("------------------------------------------------\n");

    for (int i = 0; i < car_count; i++) {
        if (_stricmp(cars[i].number, search_number) == 0) {
            printf("Найден автомобиль: %s %s, владелец %s, номер: %s\n",
                cars[i].brand, cars[i].color, cars[i].owner_name, cars[i].number);
            found = 1;
        }
    }
    if (!found) {
        printf("Автомобилей по номеру '%s' не найдено.\n", search_number);
    }
}

void search_by_mask() {
    if (car_count == 0) {
        printf("База данных пуста.\n");
        return;
    }

    char search_mask[20] = { 0 };
    int found = 0;

    printf("\n====== Поиск по маске номера ======\n");
    printf("Введите не полный номер автомобиля. Например (А22): ");
    scanf("%19s", search_mask);
    clear_input_buffer();

    printf("\nРезультаты поиска:\n");
    printf("------------------------------------------------\n");

    for (int i = 0; i < car_count; i++) {
        if (strncmp(search_mask, cars[i].number, strlen(search_mask)) == 0) {
            printf("Найден автомобиль по маске номера: %s. Владелец: %s, Марка: %s, Цвет: %s\n",
                cars[i].number, cars[i].owner_name, cars[i].brand, cars[i].color);
            found++;
        }
    }
    if (found == 0) {
        printf("Автомобиль с маской номера '%s' не найден.\n", search_mask);
    }
}



int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    load_from_binary_file();

    int choice = 0;
    do {
        printf("\n   ||========== БАЗА ДАННЫХ ГАИ ==========||\n");
        printf("   || 1. Добавление автомобиля            ||\n");
        printf("   || 2. Поиск по цвету и марке           ||\n");
        printf("   || 3. Поиск по ФИО владельца           ||\n");
        printf("   || 4. Поиск по госномеру               ||\n");
        printf("   || 5. Поиск по маске номера            ||\n");
        printf("   || 6. Просмотр всех автомобилей        ||\n");
        printf("   || 7. Сортировка по фамилиям владельцев||\n");
        printf("   || 8. Отсортировать список (индексы)   ||\n");
        printf("   || 9. Очистить всю базу данных         ||\n");
        printf("   || 0. Выход                            ||\n");
        printf("   ||=====================================||\n");
        printf("Ваш выбор: ");

        if (scanf_s("%d", &choice) != 1) {
            clear_input_buffer();
            choice = -1;
        }
        else {
            clear_input_buffer();
        }

        switch (choice) {
        case 1:
            add_car();
            break;
        case 2:
            search_by_color_and_mark();
            break;
        case 3:
            search_by_owner_name();
            break;
        case 4:
            search_by_number();
            break;
        case 5:
            search_by_mask();
            break;
        case 6:
            view_all_cars();
            break;
        case 7:
            shaker_sort_by_surname();
            break;
        case 8:
            SortSpiskom();
            break;
        case 9:
            clear_all_cars();
            break;
        case 0:
            printf("Выход из программы...\n");
            save_to_binary_file();
            break;
        default:
            printf("Ошибка! Введите числа от 0 до 7!\n");
        }

    } while (choice != 0);

    return 0;
}