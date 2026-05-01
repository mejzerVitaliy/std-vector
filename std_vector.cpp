#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>

/*
 В бібліотеці STL є багато контейнерів.
 Вони поділяються на категорії:

    Послідовні контейнери (Sequence containers): -
    1. [+] vector
    2. [ ] list
    3. [ ] forward_list
    4. [ ] deque
    5. [ ] array

    Асоціативні контейнери (Associative containers): -бінарне дерево
    6. [ ] set
    7. [ ] map
    8. [ ] multiset
    9. [ ] multimap

    Невпорядковані асоціативні контейнери (Unordered associative containers):
    10. [ ] unordered_set
    11. [ ] unordered_map
    12. [ ] unordered_multiset
    13. [ ] unordered_multimap

    Адаптори контейнерів (Container adaptors): -обмеження даних
    14. [ ] stack
    15. [ ] queue
    16. [ ] priority_queue

    17. span (C++20)
*/

void Show(const std::vector<int>& vector)
{
    std::cout << "----- VECTOR INFO -----\n";
    std::cout << "Elements: ";
    if (vector.empty())
    {
        std::cout << "None";
    }
    else
    {
        for (size_t i = 0; i < vector.size(); i++)
        {
            std::cout << vector[i] << " ";
        }
    }

    std::cout << std::endl;
    std::cout << "Size = " << vector.size() << std::endl;
    std::cout << "Capacity = " << vector.capacity() << std::endl;
    std::cout << "----------------------\n";
}

// Конструктори

void Constructors()
{
    // 1. Конструктор за замовчуванням
    std::vector<int> v1;
    Show(v1);

    // 2. Конструктор за замовчуванням, який приймає користувацький алокатор
    std::allocator<int> myAllocator;
    std::vector<int> v2(myAllocator);
    Show(v2);

    // 3. Конструктор, що приймає std::initializer_list
    std::vector<int> v3{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    Show(v3);

    // 4. Конструктор копії
    std::vector<int> v4(v3);
    Show(v4);

    // 5. Конструктор переміщення
    std::vector<int> v5(std::move(v4));
    // Після std::move v4 стає порожнім або в невизначеному стані
    Show(v4);
    Show(v5);

    // 6. Конструктор, який приймає кількість елементів
    std::vector<int> v6(10);
    Show(v6);

    // 7. Конструктор, який приймає кількість елементів і їх значення
    std::vector<int> v7(3, 100);
    Show(v7);

    // 8. Конструктор, який приймає 2 ітератори
    std::vector<int> v8(v5.begin(), v5.begin() + 4);
    Show(v8);
}

// МЕТОДИ

void MethodsDemo()
{
    std::vector<int> vector{ 10, 20, 500, 5, 0 };

    // 1. front - повертає посилання на перший елемент.
    std::cout << "vector[0] = " << vector.front() << std::endl;
    vector.front() = 100;
    std::cout << "vector[0] = " << vector.front() << std::endl;

    // 2. back - повертає посилання на останній елемент.
    std::cout << "vector[4] = " << vector.back() << std::endl;
    vector.back() = 123;
    std::cout << "vector[4] = " << vector.back() << std::endl;

    // 3. data - повертає вказівник на внутрішній масив контейнеру.
    int* ptr = vector.data();
    std::cout << "vector[2] = " << vector[2] << std::endl;
    ptr[2] = -5;
    std::cout << "vector[2] = " << vector[2] << std::endl;

    // 4. operator[] - повертає посилання на елемент за заданим індексом.
    std::cout << "vector[3] = " << vector[3] << std::endl;

    // 5. at - повертає посилання на елемент за заданим індексом. 
    // Кидає виключення типу std::out_of_range, якщо індекс виходить за границі масиву.
    try
    {
        vector.at(100) = 1000;
    }
    catch (const std::out_of_range& exc)
    {
        std::cout << "Exception: " << exc.what() << std::endl;
    }

    // 6. get_allocator - повертає алокатор, який прив'язаний до контейнера.
    auto allocator = vector.get_allocator();

    // 7. operator= - дозволяє переписувати вміст вектора новими значеннями.
    vector = { 1, 2, 3, 4, 5 };           // std::initializer_list
    vector = std::vector<int>(10, 1);    // copy assignment
    // vector = std::move(some_other_vec); // move assignment

    // 8. assign - дозволяє переписувати вміст вектора новими значеннями.
    // Схожий на оператор =, але має більше можливостей.
    vector.assign(5, 100);             // 5 елементів, значення кожного 100
    vector.assign({ 1, 2, 3, 4, 5 });  // std::initializer_list

    // 9. begin - повертає ітератор на перший елемент. Елемент можна міняти через ітератор.
    std::cout << " * vector.begin() = " << *vector.begin() << std::endl;
    *vector.begin() = 1000;

    // 10. cbegin - повертає константний ітератор на перший елемент. Елемент НЕ можна міняти.
    std::cout << " * vector.cbegin() = " << *vector.cbegin() << std::endl;

    // 11. end - повертає ітератор на кінець діапазону (за останнім елементом).
    for (auto iter = vector.begin(); iter != vector.end(); ++iter)
    {
        std::cout << *iter << " ";
    }
    std::cout << std::endl;

    // 12. cend - повертає константний ітератор на кінець діапазону.

    // 13. rbegin - повертає обернений ітератор на останній елемент.
    // Якщо написати ++, він переміститься вліво.
    // 14. rend - обернений ітератор на "початок" (перед першим елементом).
    for (auto iter = vector.rbegin(); iter != vector.rend(); ++iter)
    {
        std::cout << *iter << " ";
    }
    std::cout << std::endl;

    // 15. crbegin - константний rbegin.
    // 16. crend - константний rend.

    // 17. empty - повертає true, якщо вектор пустий.
    std::cout << "Vector is empty? " << (vector.empty() ? "Yes" : "No") << std::endl;

    // 18. size - повертає кількість елементів у векторі.
    std::cout << "Size = " << vector.size() << std::endl;

    // 19. capacity - повертає ємність вектора (скільки пам'яті виділено).
    std::cout << "Capacity = " << vector.capacity() << std::endl;

    // 20. max_size - повертає максимально можливу кількість елементів.
    std::cout << "Max size = " << vector.max_size() << std::endl;

    // 21. reserve - резервує пам'ять (збільшує capacity).
    vector.reserve(101);

    // 22. shrink_to_fit - зменшує ємність до поточного розміру.
    vector.shrink_to_fit();

    // 23. clear - очищає вектор (викликає деструктори елементів).
    vector.clear();

    // 24. insert - вставляє нові значення у вказане місце.
    vector = { 1, 2, 3, 4, 5 };
    vector.insert(vector.cbegin(), { 100, 200 });

    // 25. emplace - будує об'єкт прямо у векторі (ефективніше за insert).
    vector.emplace(vector.cend(), 1000);

    // 26. push_back - додати в кінець.
    // 27. pop_back - видалити з кінця.
    vector.push_back(-111);
    vector.pop_back();

    // 28. resize - змінює кількість елементів (не ємність).
    vector.resize(10);

    // 29. swap - поміняти вміст двох векторів.
    std::vector<int> v1 = { 1, 2, 3 }, v2 = { 4, 5, 6 };
    v1.swap(v2);

    // 30. erase - видалити елемент або діапазон за ітератором.
    std::vector<int> nums = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    nums.erase(nums.begin() + 8); // видалити 9

    // Видалення всіх непарних (класичний паттерн):
    for (auto iter = nums.begin(); iter != nums.end(); )
    {
        if (*iter % 2 != 0)
            iter = nums.erase(iter);
        else
            ++iter;
    }

    // 31. emplace_back - додає в кінець, конструюючи об'єкт на місці.
    nums.emplace_back(20);
}