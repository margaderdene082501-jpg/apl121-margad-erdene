/*
 * APL121 - Бие даалт №2 : Мини төсөл
 * Сэдэв №8 : Кофе шопын касс  ->  Кофе шопын POS
 *
 * Функцууд:
 *   read_line, read_int      - оролтыг найдвартай унших
 *   load_items, save_items   - файлаас унших / файлд хадгалах (fopen, fscanf, fprintf)
 *   add_item                 - бараа нэмэх
 *   list_items               - бүх барааг харуулах
 *   sell_item                - борлуулалт хийх (нөөц хасах)
 *   search_item              - ID эсвэл нэрээр хайх (string.h)
 *   find_by_id               - ID-аар индекс олох
 *   stock_value              - нөөцийн нийт үнэ (РЕКУРСИВ)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define NAME_LEN  50
#define FILE_NAME "data/menu.txt"

typedef struct {
    int  id;
    char name[NAME_LEN];
    int  price;   /* нэгж үнэ, MNT */
    int  stock;   /* үлдэгдэл тоо */
    int  sold;    /* нийт зарагдсан тоо */
} Item;

/* ---- Prototype-ууд ---- */
void read_line(char *buf, int size);
int  read_int(void);
int  load_items(Item items[]);
void save_items(const Item items[], int count);
void add_item(Item items[], int *count);
void list_items(const Item items[], int count);
int  find_by_id(const Item items[], int count, int id);
void sell_item(Item items[], int count);
void search_item(const Item items[], int count);
int  stock_value(const Item items[], int count, int index);

int main(void)
{
    Item items[MAX_ITEMS];
    int count = load_items(items);
    int choice;

    printf("=== Кофе шопын POS ===\n");
    do {
        printf("\n1. Бараа нэмэх\n2. Жагсаалт харах\n3. Борлуулалт\n");
        printf("4. Хайлт (ID / нэр)\n5. Нөөцийн нийт үнэ\n6. Хадгалах\n0. Гарах\n");
        printf("Сонголт: ");
        choice = read_int();

        switch (choice) {
        case 1: add_item(items, &count); break;
        case 2: list_items(items, count); break;
        case 3: sell_item(items, count); break;
        case 4: search_item(items, count); break;
        case 5: printf("Нөөцийн нийт үнэ: %d MNT\n", stock_value(items, count, 0)); break;
        case 6: save_items(items, count); break;
        case 0: save_items(items, count); printf("Баяртай!\n"); break;
        default: printf("Буруу сонголт, дахин оруулна уу.\n");
        }
    } while (choice != 0);

    return 0;
}

/* Мөр унших. Enter-ийн тэмдэгтийг хасна. EOF дээр программ дуусна. */
void read_line(char *buf, int size)
{
    if (fgets(buf, size, stdin) == NULL)
        exit(0);
    buf[strcspn(buf, "\n")] = '\0';
}

/* Бүхэл тоо буцаана. Буруу оролтод дахин асуух. */
int read_int(void)
{
    char buf[20];
    int value;

    while (1) {
        read_line(buf, sizeof buf);
        if (sscanf(buf, "%d", &value) == 1)
            return value;
        printf("Тоо оруулна уу: ");
    }
}

/* Файлаас барааг ачаална. Файл байхгүй бол 0 буцаана. */
int load_items(Item items[])
{
    FILE *fp = fopen(FILE_NAME, "r");
    int n = 0, i;

    if (fp == NULL)
        return 0;
    if (fscanf(fp, "%d", &n) != 1)
        n = 0;
    if (n > MAX_ITEMS)
        n = MAX_ITEMS;
    for (i = 0; i < n; i++) {
        if (fscanf(fp, "%d %49s %d %d %d", &items[i].id, items[i].name,
                   &items[i].price, &items[i].stock, &items[i].sold) != 5) {
            n = i;
            break;
        }
    }
    fclose(fp);
    return n;
}

/* Барааг файлд хадгална. Нэр дэх зай нь '_' болсон байна. */
void save_items(const Item items[], int count)
{
    FILE *fp = fopen(FILE_NAME, "w");
    int i;

    if (fp == NULL) {
        printf("Файл нээх боломжгүй: %s (data/ фолдер байгаа эсэхийг шалгана уу)\n", FILE_NAME);
        return;
    }
    fprintf(fp, "%d\n", count);
    for (i = 0; i < count; i++)
        fprintf(fp, "%d %s %d %d %d\n", items[i].id, items[i].name,
                items[i].price, items[i].stock, items[i].sold);
    fclose(fp);
    printf("Хадгаллаа (%d бараа).\n", count);
}

/* Шинэ бараа нэмэх. */
void add_item(Item items[], int *count)
{
    Item *it;
    char buf[NAME_LEN];
    int i;

    if (*count >= MAX_ITEMS) {
        printf("Бараа дүүрсэн байна.\n");
        return;
    }
    it = &items[*count];
    it->id = (*count > 0) ? items[*count - 1].id + 1 : 1;

    printf("Барааны нэр (зайгүй): ");
    read_line(buf, sizeof buf);
    if (strlen(buf) == 0) {
        printf("Нэр хоосон байна.\n");
        return;
    }
    strcpy(it->name, buf);
    for (i = 0; it->name[i] != '\0'; i++)
        if (it->name[i] == ' ')
            it->name[i] = '_';

    do {
        printf("Үнэ (MNT): ");
        it->price = read_int();
    } while (it->price <= 0);

    do {
        printf("Нөөц (ширхэг): ");
        it->stock = read_int();
    } while (it->stock < 0);

    it->sold = 0;
    (*count)++;
    printf("Бараа нэмэгдлээ, ID = %d\n", it->id);
}

/* Бүх барааны жагсаалт. */
void list_items(const Item items[], int count)
{
    int i;

    if (count == 0) {
        printf("Бараа алга.\n");
        return;
    }
    printf("\n%-4s %-18s %8s %6s %6s\n", "ID", "Нэр", "Үнэ", "Нөөц", "Зарсан");
    for (i = 0; i < count; i++)
        printf("%-4d %-18s %8d %6d %6d\n", items[i].id, items[i].name,
               items[i].price, items[i].stock, items[i].sold);
}

/* ID-аар барааны индекс олно. Олдохгүй бол -1. */
int find_by_id(const Item items[], int count, int id)
{
    int i;

    for (i = 0; i < count; i++)
        if (items[i].id == id)
            return i;
    return -1;
}

/* Борлуулалт: ID, тоо оруулж нөөцөөс хасна. */
void sell_item(Item items[], int count)
{
    int id, qty, idx;

    printf("Барааны ID: ");
    id = read_int();
    idx = find_by_id(items, count, id);
    if (idx < 0) {
        printf("ID олдсонгүй.\n");
        return;
    }

    printf("Тоо ширхэг: ");
    qty = read_int();
    if (qty <= 0 || qty > items[idx].stock) {
        printf("Буруу тоо. Үлдэгдэл: %d\n", items[idx].stock);
        return;
    }
    items[idx].stock -= qty;
    items[idx].sold  += qty;
    printf("%s x%d = %d MNT\n", items[idx].name, qty, qty * items[idx].price);
}

/* ID эсвэл нэрээр хайх. */
void search_item(const Item items[], int count)
{
    char key[NAME_LEN];
    int i, found = 0;

    printf("ID эсвэл нэрээр хайх: ");
    read_line(key, sizeof key);

    for (i = 0; i < count; i++) {
        int by_id = (key[0] >= '0' && key[0] <= '9' && items[i].id == atoi(key));
        if (by_id || strcmp(items[i].name, key) == 0) {
            printf("ID %d | %s | %d MNT | үлдэгдэл %d\n",
                   items[i].id, items[i].name, items[i].price, items[i].stock);
            found = 1;
        }
    }
    if (!found)
        printf("Олдсонгүй.\n");
}

/* РЕКУРСИВ: нөөцийн нийт үнэ = (үнэ * нөөц) + дараагийн барааны нийт үнэ. */
int stock_value(const Item items[], int count, int index)
{
    if (index >= count)
        return 0;
    return items[index].price * items[index].stock
         + stock_value(items, count, index + 1);
}