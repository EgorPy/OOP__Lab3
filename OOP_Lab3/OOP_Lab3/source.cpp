#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <cstdio>
#include <cstdlib>

using namespace std;

class date {
private:
    int day;
    int month;
    int year;

public:
    date() : day(1), month(1), year(2000) {}

    date(int d, int m, int y) : day(d), month(m), year(y) {}

    date(const date& other) : day(other.day), month(other.month), year(other.year) {}

    void setDate(int d, int m, int y) {
        day = d;
        month = m;
        year = y;
    }

    int getDay() const { return day; }
    int getMonth() const { return month; }
    int getYear() const { return year; }

    void input() {
        cout << "Введите дату (день месяц год): ";
        cin >> day >> month >> year;
    }

    void show() const {
        printf("%02d.%02d.%04d", day, month, year);
    }

    bool operator>(const date& other) const {
        if (year != other.year)
            return year > other.year;
        if (month != other.month)
            return month > other.month;
        return day > other.day;
    }

    bool operator==(const date& other) const {
        return (day == other.day && month == other.month && year == other.year);
    }

    bool operator<(const date& other) const {
        if (year != other.year)
            return year < other.year;
        if (month != other.month)
            return month < other.month;
        return day < other.day;
    }

    date& operator=(const date& other) {
        if (this != &other) {
            day = other.day;
            month = other.month;
            year = other.year;
        }
        return *this;
    }
};

class supplier {
private:
    char* firma;
    double payment;
    date delivery_date;
    static int count;

public:
    double raw_material;

    supplier() {
        firma = new char[1];
        firma[0] = '\0';
        raw_material = 0.0;
        payment = 0.0;
    }

    supplier(const char* f, double raw, double pay, int d = 1, int m = 1, int y = 2000) {
        firma = new char[strlen(f) + 1];
        strcpy(firma, f);
        raw_material = raw;
        payment = pay;
        delivery_date.setDate(d, m, y);
    }

    supplier(const supplier& other) {
        firma = new char[strlen(other.firma) + 1];
        strcpy(firma, other.firma);
        raw_material = other.raw_material;
        payment = other.payment;
        delivery_date = other.delivery_date;
    }

    ~supplier() {
        delete[] firma;
    }

    supplier& operator=(const supplier& other) {
        if (this != &other) {
            delete[] firma;
            firma = new char[strlen(other.firma) + 1];
            strcpy(firma, other.firma);
            raw_material = other.raw_material;
            payment = other.payment;
            delivery_date = other.delivery_date;
        }
        return *this;
    }

    const char* getFirma() const { return firma; }
    double getPayment() const { return payment; }
    date getDeliveryDate() const { return delivery_date; }

    static void incrementCount() { count++; }
    static void decrementCount() { count--; }
    static int getCount() { return count; }

    void setData(const char* f, double raw, double pay, int d = 1, int m = 1, int y = 2000) {
        delete[] firma;
        firma = new char[strlen(f) + 1];
        strcpy(firma, f);
        raw_material = raw;
        payment = pay;
        delivery_date.setDate(d, m, y);
    }

    void setDeliveryDate(int d, int m, int y) {
        delivery_date.setDate(d, m, y);
    }

    void display() const {
        double debt = raw_material - payment;
        printf("%-25s ", firma);
        delivery_date.show();
        printf(" %-15.2f %-15.2f %-15.2f\n",
            raw_material,
            payment,
            debt > 0 ? debt : 0);
    }

    friend void showUnpaid(const supplier* suppliers, int count);
    friend istream& operator>>(istream& is, supplier& s);
    friend bool operator>(const supplier& s, const date& d);
};

int supplier::count = 0;

istream& operator>>(istream& is, supplier& s) {
    char buffer[256];

    cout << "Название фирмы: ";
    is.getline(buffer, 256);
    delete[] s.firma;
    s.firma = new char[strlen(buffer) + 1];
    strcpy(s.firma, buffer);

    cout << "Сумма поставки: ";
    is >> s.raw_material;

    cout << "Сумма оплаты: ";
    is >> s.payment;

    cout << "Дата поставки" << endl;
    s.delivery_date.input();

    return is;
}

bool operator>(const supplier& s, const date& d) {
    return s.getDeliveryDate() > d;
}


void showUnpaid(const supplier* suppliers, int count) {
    printf("\nПоставщики с неполной оплатой:\n");
    printf("========================================================================================\n");
    printf("%-25s %-12s %-15s %-15s %-15s\n", "Фирма поставщик", "Дата поставки", "Сумма поставки", "Оплата", "Долг");
    printf("========================================================================================\n");

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (suppliers[i].payment < suppliers[i].raw_material) {
            double debt = suppliers[i].raw_material - suppliers[i].payment;
            printf("%-25s ", suppliers[i].firma);
            suppliers[i].delivery_date.show();
            printf(" %-15.2f %-15.2f %-15.2f\n",
                suppliers[i].raw_material,
                suppliers[i].payment,
                debt);
            found++;
        }
    }

    if (found == 0) {
        printf("%-30s\n", "Все поставщики оплачены полностью");
    }
    printf("========================================================================================\n\n");
}

void showSortedByDate(const supplier* suppliers, int count) {
    if (count == 0) return;

    supplier* sorted = new supplier[count];
    for (int i = 0; i < count; i++) {
        sorted[i] = suppliers[i];
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (sorted[j].getDeliveryDate() < sorted[j + 1].getDeliveryDate()) {
                supplier temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    printf("\nПоставщики, отсортированные по убыванию даты поставки:\n");
    printf("========================================================================================\n");
    printf("%-25s %-12s %-15s %-15s %-15s\n", "Фирма поставщик", "Дата поставки", "Сумма поставки", "Оплата", "Долг");
    printf("========================================================================================\n");

    for (int i = 0; i < count; i++) {
        double debt = sorted[i].raw_material - sorted[i].getPayment();
        printf("%-25s ", sorted[i].getFirma());
        sorted[i].getDeliveryDate().show();
        printf(" %-15.2f %-15.2f %-15.2f\n",
            sorted[i].raw_material,
            sorted[i].getPayment(),
            debt > 0 ? debt : 0);
    }
    printf("========================================================================================\n\n");

    delete[] sorted;
}

void findSuppliersBeforeDate(const supplier* suppliers, int count, const date& targetDate, supplier*& result, int& resultCount) {
    result = new supplier[count];
    resultCount = 0;

    for (int i = 0; i < count; i++) {
        if (targetDate > suppliers[i].getDeliveryDate()) {
            result[resultCount] = suppliers[i];
            resultCount++;
        }
    }
}


class Database {
private:
    const char* DB_FILENAME;
    supplier* suppliers;
    int size;
    int capacity;

    bool addToMemory(const char* firma, double raw, double pay, int d, int m, int y) {
        if (size >= capacity) {
            int newCapacity = (capacity == 0) ? 4 : capacity * 2;
            supplier* newArray = new supplier[newCapacity];

            for (int i = 0; i < size; i++) {
                newArray[i] = suppliers[i];
            }

            delete[] suppliers;
            suppliers = newArray;
            capacity = newCapacity;
        }

        suppliers[size].setData(firma, raw, pay, d, m, y);
        supplier::incrementCount();
        size++;
        return true;
    }

public:
    Database(const char* filename = "database.txt") : DB_FILENAME(filename) {
        suppliers = nullptr;
        size = 0;
        capacity = 0;
        loadFromFile();
    }

    ~Database() {
        for (int i = 0; i < size; i++) {
            supplier::decrementCount();
        }
        delete[] suppliers;
    }

    bool loadFromFile() {
        FILE* file = fopen(DB_FILENAME, "r");
        if (!file) return false;

        char line[256];
        char firma[256];
        double raw, pay;
        int day, month, year;
        int fieldNum = 0;

        while (fgets(line, sizeof(line), file)) {
            line[strcspn(line, "\n")] = '\0';

            if (strlen(line) == 0) continue;

            switch (fieldNum % 6) {
            case 0: strcpy(firma, line); break;
            case 1: raw = atof(line); break;
            case 2: pay = atof(line); break;
            case 3: day = atoi(line); break;
            case 4: month = atoi(line); break;
            case 5:
                year = atoi(line);
                addToMemory(firma, raw, pay, day, month, year);
                break;
            }
            fieldNum++;
        }

        fclose(file);
        if (size > 0) {
            printf("Загружено %d записей из файла %s\n", size, DB_FILENAME);
        }
        return true;
    }

    bool saveToFile() {
        FILE* file = fopen(DB_FILENAME, "w");
        if (!file) return false;

        for (int i = 0; i < size; i++) {
            fprintf(file, "%s\n", suppliers[i].getFirma());
            fprintf(file, "%.2f\n", suppliers[i].raw_material);
            fprintf(file, "%.2f\n", suppliers[i].getPayment());
            fprintf(file, "%d\n", suppliers[i].getDeliveryDate().getDay());
            fprintf(file, "%d\n", suppliers[i].getDeliveryDate().getMonth());
            fprintf(file, "%d\n", suppliers[i].getDeliveryDate().getYear());
        }

        fclose(file);
        printf("Сохранено %d записей в файл %s\n", size, DB_FILENAME);
        return true;
    }

    bool addSupplier() {
        if (size >= capacity) {
            int newCapacity = (capacity == 0) ? 4 : capacity * 2;
            supplier* newArray = new supplier[newCapacity];

            for (int i = 0; i < size; i++) {
                newArray[i] = suppliers[i];
            }

            delete[] suppliers;
            suppliers = newArray;
            capacity = newCapacity;
        }

        cin >> suppliers[size];
        size++;

        return saveToFile();
    }

    void printAll() {
        if (size == 0) {
            printf("\nБаза данных пуста\n");
            return;
        }

        printf("\n");
        printf("========================================================================================\n");
        printf("%-25s %-12s %-15s %-15s %-15s\n", "Фирма поставщик", "Дата поставки", "Сумма поставки", "Оплата", "Долг");
        printf("========================================================================================\n");

        double total_raw = 0;
        double total_payment = 0;

        for (int i = 0; i < size; i++) {
            suppliers[i].display();
            total_raw += suppliers[i].raw_material;
            total_payment += suppliers[i].getPayment();
        }

        printf("========================================================================================\n");
        printf("%-25s %-12s %-15.2f %-15.2f %-15.2f\n", "ИТОГО:", "", total_raw, total_payment, total_raw - total_payment);
        printf("Всего записей: %d\n", size);
        printf("\n");
    }

    void searchByFirma(const char* firma) {
        printf("\nРезультаты поиска для \"%s\":\n", firma);
        printf("========================================================================================\n");
        printf("%-25s %-12s %-15s %-15s %-15s\n", "Фирма поставщик", "Дата поставки", "Сумма поставки", "Оплата", "Долг");
        printf("========================================================================================\n");

        int found = 0;
        for (int i = 0; i < size; i++) {
            if (strcmp(suppliers[i].getFirma(), firma) == 0) {
                suppliers[i].display();
                found++;
            }
        }

        if (found == 0) {
            printf("%-30s\n", "Поставщик не найден");
        }
        printf("========================================================================================\n\n");
    }

    void showUnpaid() {
        ::showUnpaid(suppliers, size);
    }

    void showSortedByDate() {
        ::showSortedByDate(suppliers, size);
    }

    void findSuppliersBeforeDate() {
        if (size == 0) {
            printf("База данных пуста!\n");
            return;
        }

        date targetDate;
        cout << "Введите дату для сравнения (день месяц год): ";
        targetDate.input();

        supplier* result = new supplier[size];
        int resultCount = 0;

        for (int i = 0; i < size; i++) {
            if (targetDate > suppliers[i].getDeliveryDate()) {
                result[resultCount] = suppliers[i];
                resultCount++;
            }
        }

        if (resultCount == 0) {
            printf("\nНет поставщиков с датой поставки ранее ");
            targetDate.show();
            printf("\n");
        }
        else {
            printf("\nПоставщики с датой поставки ранее ");
            targetDate.show();
            printf(":\n");
            printf("========================================================================================\n");
            printf("%-25s %-12s %-15s %-15s %-15s\n", "Фирма поставщик", "Дата поставки", "Сумма поставки", "Оплата", "Долг");
            printf("========================================================================================\n");

            for (int i = 0; i < resultCount; i++) {
                double debt = result[i].raw_material - result[i].getPayment();
                printf("%-25s ", result[i].getFirma());
                result[i].getDeliveryDate().show();
                printf(" %-15.2f %-15.2f %-15.2f\n",
                    result[i].raw_material,
                    result[i].getPayment(),
                    debt > 0 ? debt : 0);
            }
            printf("========================================================================================\n\n");
        }

        delete[] result;
    }

    int getSize() const { return size; }
};


void safeInput(char* buffer, int size) {
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
}

void printMenu() {
    printf("\n");
    printf("=============== База данных: поставщики сырья ===============\n");
    printf("1. Добавить нового поставщика (используя оператор >>)\n");
    printf("2. Показать всех поставщиков\n");
    printf("3. Поиск по названию фирмы\n");
    printf("4. Показать поставщиков с неполной оплатой\n");
    printf("5. Сортировка по убыванию даты поставки (используя оператор >)\n");
    printf("6. Найти поставщиков с датой поставки ранее заданной (оператор >)\n");
    printf("7. Сохранить и выйти\n");
    printf("8. Выйти без сохранения\n");
    printf("=============================================================\n");
    printf("Выберите действие: ");
}

int main() {
    setlocale(LC_ALL, "Russian");

    system("chcp 1251 > nul");

    Database db;
    int choice;
    char firma[256];
    double raw, payment;
    int day, month, year;

    while (true) {
        printMenu();
        scanf("%d", &choice);
        getchar();

        switch (choice) {
        case 1: {
            system("cls");
            printf("=== Добавление нового поставщика (используя оператор >>) ===\n");
            if (db.addSupplier()) {
                printf("Поставщик успешно добавлен и сохранен в файл!\n");
            }
            else {
                printf("Ошибка при добавлении поставщика!\n");
            }
            break;
        }

        case 2:
            system("cls");
            printf("=== Список всех поставщиков ===\n");
            db.printAll();
            break;

        case 3:
            system("cls");
            printf("=== Поиск поставщика ===\n");
            printf("Введите название фирмы: ");
            fgets(firma, sizeof(firma), stdin);
            firma[strcspn(firma, "\n")] = '\0';
            db.searchByFirma(firma);
            break;

        case 4:
            system("cls");
            printf("=== Поставщики с неполной оплатой ===\n");
            db.showUnpaid();
            break;

        case 5:
            system("cls");
            printf("=== Сортировка поставщиков по убыванию даты поставки ===\n");
            db.showSortedByDate();
            break;

        case 6:
            system("cls");
            printf("=== Поиск поставщиков с датой поставки ранее заданной (используя оператор >) ===\n");
            db.findSuppliersBeforeDate();
            break;

        case 7:
            if (db.saveToFile()) {
                printf("Данные сохранены. Программа завершена.\n");
            }
            else {
                printf("Ошибка при сохранении!\n");
            }
            return 0;

        case 8:
            printf("Программа завершена без сохранения.\n");
            return 0;

        default:
            system("cls");
            printf("Неверный номер функции! Попробуйте снова.\n");
            break;
        }
    }

    return 0;
}
