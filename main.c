#include <stdio.h>   // Для ввода/вывода (printf, scanf)
#include <stdlib.h>  // Для работы с файлами (FILE, fopen, fclose)
#include <string.h>  // Для работы со строками (strcpy, strcmp)
#include <windows.h>

#define MAX_EXPENSES 1000  // Максимальное количество расходов
#define MAX_CATEGORY_LEN 50
#define MAX_DATE_LEN 11

// Структура для одного расхода
struct Expense
{
    char date[MAX_DATE_LEN];           // Дата в формате "дд.мм.гггг"
    char category[MAX_CATEGORY_LEN];   // Категория расхода
    float amount;                      // Сумма расхода
};

// Глобальный массив для хранения всех расходов
struct Expense expenses[MAX_EXPENSES];
int expenseCount = 0;  // Текущее количество записей расходов

// --- Функция для загрузки расходов из файла ---
void loadExpenses(const char *filename)
{
    FILE *file = fopen(filename, "r");  // Открываем файл на чтение
    
    if (!file)
        return;  // Если файл не найден — выходим из функции

    // Чтение данных построчно, пока есть что читать
    while (fscanf(file, "%10s %29s %f", 
                  expenses[expenseCount].date,
                  expenses[expenseCount].category,
                  &expenses[expenseCount].amount) == 3)
    {
        expenseCount++;  // Увеличиваем счётчик после успешного чтения
        
        if (expenseCount >= MAX_EXPENSES)
            break;  // Прерываем, если достигли максимума
    }

    fclose(file);  // Закрываем файл
}

// --- Функция для сохранения одного расхода в файл ---
void saveExpenseToFile(const char *filename, struct Expense e)
{
    FILE *file = fopen(filename, "a");  // Открываем файл в режиме добавления

    if (!file)
    {
        printf("Ошибка при сохранении файла!\n");
        return;
    }

    // Записываем дату, категорию и сумму в файл через пробел
    fprintf(file, "%s %s %.2f\n", e.date, e.category, e.amount);

    fclose(file);  // Закрываем файл
}

// --- Функция для добавления нового расхода ---
void addExpense()
{
    // Проверяем, не превышен ли лимит
    if (expenseCount >= MAX_EXPENSES)
    {
        printf("Превышен лимит расходов!\n");
        return;
    }

    struct Expense e;  // Создаём новую переменную для расхода

    // Считываем данные от пользователя
    printf("Введите дату (дд.мм.гггг): ");
    scanf("%10s", e.date);

    printf("Введите категорию: ");
    scanf("%29s", e.category);

    printf("Введите сумму: ");
    scanf("%f", &e.amount);

    // Добавляем в массив и сохраняем в файл
    expenses[expenseCount++] = e;
    saveExpenseToFile("expenses.txt", e);

    printf("Расход добавлен!\n");
}

// --- Функция для отображения всех расходов ---
void showAllExpenses()
{
    if (expenseCount == 0)
    {
        printf("Нет данных о расходах.\n");
        return;
    }

    // Заголовок таблицы
    printf("\n--- Все расходы ---\n");
    printf("%-12s%-50s%s\n", "Дата", "Категория", "Сумма");
    printf("------------------------------------------\n");

    // Выводим каждую запись
    for (int i = 0; i < expenseCount; i++)
    {
        printf("%-12s%-50s%.2f руб.\n", 
               expenses[i].date,
               expenses[i].category,
               expenses[i].amount);
    }
}

// --- Функция для вывода статистики ---
void showStats()
{
    if (expenseCount == 0)
    {
        printf("Нет данных для анализа.\n");
        return;
    }

    float total = 0;                // Общая сумма
    float max = expenses[0].amount; // Самая большая трата (начинаем с первой)

    // Считаем сумму и находим максимум
    for (int i = 0; i < expenseCount; i++)
    {
        total += expenses[i].amount;

        if (expenses[i].amount > max)
        {
            max = expenses[i].amount;
        }
    }

    float average = total / expenseCount;  // Среднее значение

    // Выводим статистику
    printf("\n--- Статистика ---\n");
    printf("Всего потрачено: %.2f руб.\n", total);
    printf("Средняя трата: %.2f руб.\n", average);
    printf("Максимальная трата: %.2f руб.\n", max);
}

// --- Функция для отображения меню пользователя ---
void showMenu()
{
    printf("\n=== Трекер расходов ===\n");
    printf("1. Добавить расход\n");
    printf("2. Показать все расходы\n");
    printf("3. Показать статистику\n");
    printf("4. Выход\n");
    printf("Выберите пункт: ");
}

// --- Главная функция программы ---
int main()
{
    loadExpenses("expenses.txt");  // Загружаем данные из файла (если он есть)

    int choice;  // Переменная для хранения выбора пользователя

    // Основной цикл меню
    do
    {
        // Переключаем консоль в UTF-8
        SetConsoleOutputCP(65001); // 65001 = UTF-8
        SetConsoleCP(65001);

        showMenu();     // Показываем меню
        scanf("%d", &choice);  // Считываем выбор

        // Очистка буфера ввода
        while (getchar() != '\n');

        // Выполняем действия по выбору
        switch (choice)
        {
        case 1:
            addExpense();  // Добавить расход
            break;
        case 2:
            showAllExpenses();  // Показать все расходы
            break;
        case 3:
            showStats();  // Показать статистику
            break;
        case 4:
            printf("Выход из программы.\n");  // Завершение
            break;
        default:
            printf("Неверный выбор.\n");  // Ошибка выбора
        }

    } while (choice != 4);  // Пока пользователь не выбрал "Выход"

    return 0;  // Возвращаем 0 — признак успешного завершения
}