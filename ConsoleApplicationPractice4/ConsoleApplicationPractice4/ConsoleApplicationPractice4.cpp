#include <iostream>
#include <omp.h> // Підключаємо бібліотеку OpenMP

/**
 * @brief Приклад 1: Використання паралельної області
 */
void example1() {
    std::cout << "\n--- Приклад 1: Базова паралельна область ---" << std::endl;

#pragma omp parallel
    {
        // Кожен потік викликає функцію, щоб отримати свій номер
        std::cout << "The parallel region is executed by thread "
            << omp_get_thread_num() << std::endl;
    } // -- Кінець паралельної області --
}

/**
 * @brief Приклад 2: Використання опції num_threads
 */
void example2() {
    std::cout << "\n--- Приклад 2: Опція num_threads(10) ---" << std::endl;

    // Явно вказуємо, що паралельна область має виконатися 10-ма потоками
#pragma omp parallel num_threads(10)
    {
        // Цей код виконають 10 потоків
        std::cout << "Thread " << omp_get_thread_num()
            << " is executing (Example 2)." << std::endl;
    }
}

/**
 * @brief Приклад 3: Визначення фіксованої кількості потоків
 */
void example3() {
    std::cout << "\n--- Приклад 3: omp_set_dynamic та omp_set_num_threads ---" << std::endl;

    // Вимикає динамічну зміну кількості потоків
    omp_set_dynamic(0);

    // Встановлює кількість потоків за замовчуванням (16) для наступних паралельних областей
    omp_set_num_threads(16);

    // Директива parallel з опцією num_threads(10)
#pragma omp parallel num_threads(10)
    {
        // Цей код все одно виконають 10 потоків, 
        // оскільки опція num_threads(10) має вищий пріоритет 
        // над функцією omp_set_num_threads(16)

        // Використовуємо #pragma omp single, щоб повідомлення
        // вивелося лише один раз, а не 10 разів.
#pragma omp single
        {
            std::cout << "Parallel region (Example 3) executed with "
                << omp_get_num_threads() // Повертає кількість потоків в активній області
                << " threads." << std::endl;
        }
    }
}

/**
 * @brief Завдання 2: Визначення версії OpenMP (ВИПРАВЛЕНО)
 */
void check_version() {
    std::cout << "--- Завдання 2: Перевірка версії OpenMP ---" << std::endl;

    // Директива препроцесора #ifdef перевіряє, чи визначено макрос _OPENMP.
    // Він визначається компілятором, лише якщо ввімкнено підтримку OpenMP.
#ifdef _OPENMP
    // Макрос _OPENMP містить дату версії стандарту у форматі РРРРММ
    std::cout << "Підтримувана версія OpenMP: " << _OPENMP << std::endl;
#else
    // Якщо _OPENMP не визначено, значить програма компілюється без підтримки OpenMP
    std::cout << "OpenMP не увімкнено (компілюйте з прапором -fopenmp)." << std::endl;
#endif
}

/**
 * @brief Головна функція, що запускає всі приклади
 */
int main() {
    // Завдання 2
    check_version();

    // Завдання 1 - Приклад 1
    example1();

    // Завдання 1 - Приклад 2
    example2();

    // Завдання 1 - Приклад 3
    example3();

    return 0;
}