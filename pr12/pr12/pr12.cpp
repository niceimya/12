#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <queue>
#include <chrono>
#include <unordered_map>
#include <iomanip>
#include <algorithm>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;
using namespace chrono;

// ======================== ЧАСТЬ 1: СТРУКТУРЫ ДАННЫХ ========================

// Узел иерархии (подразделение или категория меню)
template<typename T>
class TreeNode {
public:
    T data;
    vector<TreeNode<T>*> children;

    TreeNode(T value) : data(value) {}

    void addChild(TreeNode* child) {
        children.push_back(child);
    }
};

// Подразделение компании
class Department {
public:
    string name;
    int id;
    int employeeCount;

    Department(string n, int i, int emp) : name(n), id(i), employeeCount(emp) {}

    void print() const {
        cout << name << " (ID:" << id << ", сотрудников:" << employeeCount << ")";
    }
};

// Категория меню
class MenuCategory {
public:
    string name;
    int level;
    int itemCount;

    MenuCategory(string n, int lvl, int count) : name(n), level(lvl), itemCount(count) {}

    void print() const {
        cout << name << " (уровень:" << level << ", блюд:" << itemCount << ")";
    }
};

// ======================== ЧАСТЬ 2: АЛГОРИТМ 1 - ФАКТОРИАЛ ========================

class Factorial {
private:
    long long recursiveCalls;
    long long iterativeCalls;

public:
    Factorial() : recursiveCalls(0), iterativeCalls(0) {}

    // Рекурсивная реализация
    long long recursive(int n) {
        recursiveCalls++;
        if (n <= 1) return 1;
        return n * recursive(n - 1);
    }

    // Итеративная реализация
    long long iterative(int n) {
        iterativeCalls = 0;
        long long result = 1;
        for (int i = 2; i <= n; i++) {
            iterativeCalls++;
            result *= i;
        }
        return result;
    }

    void analyze(int n) {
        cout << "\n=== АНАЛИЗ ФАКТОРИАЛА (" << n << "!) ===" << endl;

        // Рекурсивный подсчёт
        recursiveCalls = 0;
        auto start = high_resolution_clock::now();
        long long recResult = recursive(n);
        auto end = high_resolution_clock::now();
        auto recTime = duration_cast<microseconds>(end - start).count();

        cout << "Рекурсивно:" << endl;
        cout << "  Результат: " << recResult << endl;
        cout << "  Время: " << recTime << " мкс" << endl;
        cout << "  Вызовов: " << recursiveCalls << endl;
        cout << "  Сложность: O(n)" << endl;

        // Итеративный подсчёт
        auto start2 = high_resolution_clock::now();
        long long iterResult = iterative(n);
        auto end2 = high_resolution_clock::now();
        auto iterTime = duration_cast<microseconds>(end2 - start2).count();

        cout << "\nИтеративно:" << endl;
        cout << "  Результат: " << iterResult << endl;
        cout << "  Время: " << iterTime << " мкс" << endl;
        cout << "  Итераций: " << iterativeCalls << endl;
        cout << "  Сложность: O(n)" << endl;

        // Сравнение
        cout << "\nСравнение:" << endl;
        long long diff = (recTime > iterTime) ? (recTime - iterTime) : (iterTime - recTime);
        cout << "  Рекурсия медленнее на: " << diff << " мкс" << endl;
        cout << "  Рекурсия использует стек вызовов, итерация - нет" << endl;
    }
};

// ======================== ЧАСТЬ 3: АЛГОРИТМ 2 - ЧИСЛА ФИБОНАЧЧИ ========================

class Fibonacci {
private:
    long long naiveCalls;
    long long memoCalls;
    unordered_map<int, long long> memo;

public:
    Fibonacci() : naiveCalls(0), memoCalls(0) {}

    // Наивная рекурсия (экспоненциальная сложность)
    long long naiveRecursive(int n) {
        naiveCalls++;
        if (n <= 1) return n;
        return naiveRecursive(n - 1) + naiveRecursive(n - 2);
    }

    // Рекурсия с мемоизацией
    long long memoRecursive(int n) {
        memoCalls++;
        if (n <= 1) return n;

        if (memo.find(n) != memo.end()) {
            return memo[n];
        }

        memo[n] = memoRecursive(n - 1) + memoRecursive(n - 2);
        return memo[n];
    }

    // Итеративная реализация
    long long iterative(int n) {
        if (n <= 1) return n;

        long long prev2 = 0, prev1 = 1, current = 0;
        for (int i = 2; i <= n; i++) {
            current = prev1 + prev2;
            prev2 = prev1;
            prev1 = current;
        }
        return current;
    }

    void analyze(int n) {
        cout << "\n=== АНАЛИЗ ЧИСЕЛ ФИБОНАЧЧИ (F(" << n << ")) ===" << endl;

        long long naiveTime = 0;
        long long naiveResult = 0;

        // 1. Наивная рекурсия (только для n <= 35, иначе слишком долго)
        if (n <= 35) {
            naiveCalls = 0;
            memo.clear();

            auto start = high_resolution_clock::now();
            naiveResult = naiveRecursive(n);
            auto end = high_resolution_clock::now();
            naiveTime = duration_cast<microseconds>(end - start).count();

            cout << "\n1. Наивная рекурсия:" << endl;
            cout << "   Результат: " << naiveResult << endl;
            cout << "   Время: " << naiveTime << " мкс" << endl;
            cout << "   Вызовов: " << naiveCalls << endl;
            cout << "   Сложность: O(2^n) - экспоненциальная" << endl;
        }
        else {
            cout << "\n1. Наивная рекурсия: не вычисляется при n>35 (слишком долго)" << endl;
            cout << "   Ожидаемое количество вызовов: ~" << pow(1.618, n) / sqrt(5) << endl;
        }

        // 2. Рекурсия с мемоизацией
        memoCalls = 0;
        memo.clear();

        auto start2 = high_resolution_clock::now();
        long long memoResult = memoRecursive(n);
        auto end2 = high_resolution_clock::now();
        auto memoTime = duration_cast<microseconds>(end2 - start2).count();

        cout << "\n2. Рекурсия с мемоизацией:" << endl;
        cout << "   Результат: " << memoResult << endl;
        cout << "   Время: " << memoTime << " мкс" << endl;
        cout << "   Вызовов: " << memoCalls << endl;
        cout << "   Сложность: O(n) - линейная" << endl;

        // 3. Итеративная реализация
        auto start3 = high_resolution_clock::now();
        long long iterResult = iterative(n);
        auto end3 = high_resolution_clock::now();
        auto iterTime = duration_cast<microseconds>(end3 - start3).count();

        cout << "\n3. Итеративная реализация:" << endl;
        cout << "   Результат: " << iterResult << endl;
        cout << "   Время: " << iterTime << " мкс" << endl;
        cout << "   Сложность: O(n) - линейная, без рекурсии" << endl;

        // Сравнение
        cout << "\nСравнение версий:" << endl;
        if (n <= 35) {
            if (naiveTime > memoTime) {
                cout << "  Мемоизация быстрее наивной в " << (naiveTime / max(memoTime, 1LL)) << " раз" << endl;
            }
            else {
                cout << "  Наивная быстрее (только для малых n)" << endl;
            }
        }
        if (memoTime > iterTime) {
            cout << "  Итерация быстрее мемоизации на " << (memoTime - iterTime) << " мкс" << endl;
        }
        else {
            cout << "  Мемоизация быстрее итерации на " << (iterTime - memoTime) << " мкс" << endl;
        }
    }
};

// ======================== ЧАСТЬ 4: АЛГОРИТМ 3 - ПОДСЧЁТ ВСЕХ СОТРУДНИКОВ ========================

class EmployeeCounter {
private:
    int recursiveCalls;
    int iterativeCalls;

public:
    EmployeeCounter() : recursiveCalls(0), iterativeCalls(0) {}

    // Рекурсивный подсчёт сотрудников в иерархии
    int recursiveCount(TreeNode<Department>* node) {
        recursiveCalls++;
        if (!node) return 0;

        int total = node->data.employeeCount;
        for (auto child : node->children) {
            total += recursiveCount(child);
        }
        return total;
    }

    // Итеративный подсчёт с использованием стека
    int iterativeCount(TreeNode<Department>* root) {
        iterativeCalls = 0;
        if (!root) return 0;

        int total = 0;
        stack<TreeNode<Department>*> st;
        st.push(root);

        while (!st.empty()) {
            iterativeCalls++;
            TreeNode<Department>* current = st.top();
            st.pop();

            total += current->data.employeeCount;

            // Добавляем детей в стек
            for (auto child : current->children) {
                st.push(child);
            }
        }
        return total;
    }

    void analyze(TreeNode<Department>* root) {
        cout << "\n=== АНАЛИЗ ПОДСЧЁТА СОТРУДНИКОВ ===" << endl;

        // Рекурсивный обход
        recursiveCalls = 0;
        auto start = high_resolution_clock::now();
        int recResult = recursiveCount(root);
        auto end = high_resolution_clock::now();
        auto recTime = duration_cast<microseconds>(end - start).count();

        cout << "\nРекурсивный обход:" << endl;
        cout << "  Всего сотрудников: " << recResult << endl;
        cout << "  Время: " << recTime << " мкс" << endl;
        cout << "  Вызовов функции: " << recursiveCalls << endl;

        // Итеративный обход
        auto start2 = high_resolution_clock::now();
        int iterResult = iterativeCount(root);
        auto end2 = high_resolution_clock::now();
        auto iterTime = duration_cast<microseconds>(end2 - start2).count();

        cout << "\nИтеративный обход (стек):" << endl;
        cout << "  Всего сотрудников: " << iterResult << endl;
        cout << "  Время: " << iterTime << " мкс" << endl;
        cout << "  Итераций: " << iterativeCalls << endl;

        cout << "\nСравнение:" << endl;
        cout << "  Рекурсия проще для понимания, итерация экономит память стека" << endl;
        long long diff = (recTime > iterTime) ? (recTime - iterTime) : (iterTime - recTime);
        cout << "  Разница во времени: " << diff << " мкс" << endl;
    }
};

// ======================== ЧАСТЬ 5: АЛГОРИТМ 4 - ОБХОД МЕНЮ ========================

class MenuTraversal {
private:
    int recursiveCalls;
    int iterativeCalls;

public:
    MenuTraversal() : recursiveCalls(0), iterativeCalls(0) {}

    // Рекурсивный обход с выводом уровней
    void recursiveTraverse(TreeNode<MenuCategory>* node, int level = 0) {
        recursiveCalls++;
        if (!node) return;

        // Вывод с отступами
        for (int i = 0; i < level; i++) cout << "  ";
        node->data.print();
        cout << endl;

        for (auto child : node->children) {
            recursiveTraverse(child, level + 1);
        }
    }

    // Итеративный обход с использованием стека
    void iterativeTraverse(TreeNode<MenuCategory>* root) {
        iterativeCalls = 0;
        if (!root) return;

        stack<pair<TreeNode<MenuCategory>*, int>> st;
        st.push(make_pair(root, 0));

        while (!st.empty()) {
            iterativeCalls++;
            pair<TreeNode<MenuCategory>*, int> p = st.top();
            TreeNode<MenuCategory>* node = p.first;
            int level = p.second;
            st.pop();

            // Вывод с отступами
            for (int i = 0; i < level; i++) cout << "  ";
            node->data.print();
            cout << endl;

            // Складываем детей в обратном порядке для сохранения порядка
            for (int i = node->children.size() - 1; i >= 0; i--) {
                st.push(make_pair(node->children[i], level + 1));
            }
        }
    }

    void analyze(TreeNode<MenuCategory>* root) {
        cout << "\n=== АНАЛИЗ ОБХОДА МЕНЮ ===" << endl;

        cout << "\nРекурсивный обход:" << endl;
        recursiveCalls = 0;
        auto start = high_resolution_clock::now();
        recursiveTraverse(root);
        auto end = high_resolution_clock::now();
        auto recTime = duration_cast<microseconds>(end - start).count();

        cout << "\nСтатистика рекурсии:" << endl;
        cout << "  Вызовов: " << recursiveCalls << endl;
        cout << "  Время: " << recTime << " мкс" << endl;

        cout << "\nИтеративный обход (стек):" << endl;
        auto start2 = high_resolution_clock::now();
        iterativeTraverse(root);
        auto end2 = high_resolution_clock::now();
        auto iterTime = duration_cast<microseconds>(end2 - start2).count();

        cout << "\nСтатистика итерации:" << endl;
        cout << "  Итераций: " << iterativeCalls << endl;
        cout << "  Время: " << iterTime << " мкс" << endl;

        cout << "\nСравнение:" << endl;
        cout << "  Рекурсия интуитивно понятна для деревьев" << endl;
        cout << "  Итерация безопаснее для глубоких деревьев (нет переполнения стека)" << endl;
    }
};

// ======================== ЧАСТЬ 6: ПОСТРОЕНИЕ ТЕСТОВЫХ ДАННЫХ ========================

TreeNode<Department>* buildDepartmentHierarchy() {
    // Создаём корневой узел (Головной офис)
    TreeNode<Department>* root = new TreeNode<Department>(
        Department("Головной офис", 1, 100)
    );

    // Отделы первого уровня
    TreeNode<Department>* it = new TreeNode<Department>(
        Department("IT Департамент", 2, 50)
    );
    TreeNode<Department>* hr = new TreeNode<Department>(
        Department("HR Департамент", 3, 20)
    );
    TreeNode<Department>* finance = new TreeNode<Department>(
        Department("Финансовый департамент", 4, 30)
    );

    root->addChild(it);
    root->addChild(hr);
    root->addChild(finance);

    // Подотделы IT
    TreeNode<Department>* dev = new TreeNode<Department>(
        Department("Разработка", 5, 25)
    );
    TreeNode<Department>* qa = new TreeNode<Department>(
        Department("Тестирование", 6, 15)
    );
    TreeNode<Department>* devops = new TreeNode<Department>(
        Department("DevOps", 7, 10)
    );

    it->addChild(dev);
    it->addChild(qa);
    it->addChild(devops);

    // Команды в разработке
    TreeNode<Department>* frontend = new TreeNode<Department>(
        Department("Frontend", 8, 10)
    );
    TreeNode<Department>* backend = new TreeNode<Department>(
        Department("Backend", 9, 10)
    );
    TreeNode<Department>* mobile = new TreeNode<Department>(
        Department("Mobile", 10, 5)
    );

    dev->addChild(frontend);
    dev->addChild(backend);
    dev->addChild(mobile);

    return root;
}

TreeNode<MenuCategory>* buildMenuHierarchy() {
    // Корень меню
    TreeNode<MenuCategory>* root = new TreeNode<MenuCategory>(
        MenuCategory("Меню ресторана", 0, 50)
    );

    // Основные категории
    TreeNode<MenuCategory>* salads = new TreeNode<MenuCategory>(
        MenuCategory("Салаты", 1, 8)
    );
    TreeNode<MenuCategory>* soups = new TreeNode<MenuCategory>(
        MenuCategory("Супы", 1, 5)
    );
    TreeNode<MenuCategory>* mains = new TreeNode<MenuCategory>(
        MenuCategory("Горячие блюда", 1, 12)
    );
    TreeNode<MenuCategory>* desserts = new TreeNode<MenuCategory>(
        MenuCategory("Десерты", 1, 7)
    );
    TreeNode<MenuCategory>* drinks = new TreeNode<MenuCategory>(
        MenuCategory("Напитки", 1, 10)
    );

    root->addChild(salads);
    root->addChild(soups);
    root->addChild(mains);
    root->addChild(desserts);
    root->addChild(drinks);

    // Подкатегории салатов
    TreeNode<MenuCategory>* vegSalads = new TreeNode<MenuCategory>(
        MenuCategory("Овощные салаты", 2, 4)
    );
    TreeNode<MenuCategory>* meatSalads = new TreeNode<MenuCategory>(
        MenuCategory("Мясные салаты", 2, 3)
    );
    TreeNode<MenuCategory>* fishSalads = new TreeNode<MenuCategory>(
        MenuCategory("Рыбные салаты", 2, 1)
    );

    salads->addChild(vegSalads);
    salads->addChild(meatSalads);
    salads->addChild(fishSalads);

    // Подкатегории горячих блюд
    TreeNode<MenuCategory>* meatDishes = new TreeNode<MenuCategory>(
        MenuCategory("Мясные блюда", 2, 6)
    );
    TreeNode<MenuCategory>* fishDishes = new TreeNode<MenuCategory>(
        MenuCategory("Рыбные блюда", 2, 3)
    );
    TreeNode<MenuCategory>* vegDishes = new TreeNode<MenuCategory>(
        MenuCategory("Вегетарианские", 2, 3)
    );

    mains->addChild(meatDishes);
    mains->addChild(fishDishes);
    mains->addChild(vegDishes);

    return root;
}

// ======================== ЧАСТЬ 7: ГЛАВНАЯ ФУНКЦИЯ ========================

int main() {
    // Настройка вывода для Windows
#ifdef _WIN32
    SetConsoleOutputCP(1251);
    system("chcp 1251 > nul");
#endif

    cout << "================================================================" << endl;
    cout << "     ПРАКТИЧЕСКАЯ РАБОТА: РЕКУРСИВНЫЕ И ИТЕРАТИВНЫЕ АЛГОРИТМЫ" << endl;
    cout << "              Тема: Корпоративное питание                      " << endl;
    cout << "================================================================" << endl;

    // ===== АЛГОРИТМ 1: Факториал =====
    Factorial fact;
    fact.analyze(5);
    fact.analyze(10);

    // ===== АЛГОРИТМ 2: Числа Фибоначчи =====
    Fibonacci fib;
    fib.analyze(10);
    fib.analyze(20);
    fib.analyze(30);

    // ===== АЛГОРИТМ 3: Подсчёт сотрудников =====
    cout << "\n================================================================" << endl;
    cout << "     АЛГОРИТМ 3: ПОДСЧЁТ СОТРУДНИКОВ (ИЕРАРХИЯ ПОДРАЗДЕЛЕНИЙ)" << endl;
    cout << "================================================================" << endl;

    TreeNode<Department>* deptTree = buildDepartmentHierarchy();
    EmployeeCounter counter;
    counter.analyze(deptTree);

    // ===== АЛГОРИТМ 4: Обход меню =====
    cout << "\n================================================================" << endl;
    cout << "          АЛГОРИТМ 4: ОБХОД МЕНЮ (ИЕРАРХИЧЕСКАЯ СТРУКТУРА)" << endl;
    cout << "================================================================" << endl;

    TreeNode<MenuCategory>* menuTree = buildMenuHierarchy();
    MenuTraversal traversal;
    traversal.analyze(menuTree);

    // ===== ВЫВОД ОБЩЕГО АНАЛИЗА =====
    cout << "\n================================================================" << endl;
    cout << "                    ОБЩИЙ ВЫВОД И РЕКОМЕНДАЦИИ" << endl;
    cout << "================================================================" << endl;
    cout << "\n1. Факториал:" << endl;
    cout << "   - Итеративный алгоритм эффективнее по памяти" << endl;
    cout << "   - Рекурсия имеет накладные расходы на вызовы" << endl;
    cout << "   - Рекомендация: использовать итерацию для больших n" << endl;

    cout << "\n2. Числа Фибоначчи:" << endl;
    cout << "   - Наивная рекурсия имеет экспоненциальную сложность O(2^n)" << endl;
    cout << "   - Мемоизация улучшает до O(n) за счёт кэширования" << endl;
    cout << "   - Итерация даёт лучшую производительность" << endl;
    cout << "   - Рекомендация: использовать итерацию или мемоизацию" << endl;

    cout << "\n3. Подсчёт сотрудников (обход дерева):" << endl;
    cout << "   - Оба подхода имеют линейную сложность O(n)" << endl;
    cout << "   - Рекурсия проще для реализации и понимания" << endl;
    cout << "   - Итерация безопаснее для глубоких деревьев" << endl;
    cout << "   - Рекомендация: рекурсия для небольших деревьев, итерация для глубоких" << endl;

    cout << "\n4. Обход меню:" << endl;
    cout << "   - Рекурсивный обход естественен для иерархических структур" << endl;
    cout << "   - Итеративный требует явного управления стеком" << endl;
    cout << "   - Рекомендация: рекурсия при гарантированной неглубокой вложенности" << endl;

    cout << "\n================================================================" << endl;
    cout << "                    ТЕОРЕТИЧЕСКАЯ ОЦЕНКА СЛОЖНОСТИ" << endl;
    cout << "================================================================" << endl;
    cout << "\nРекурсивные алгоритмы:" << endl;
    cout << "  - Временная сложность: O(n) для линейных, O(2^n) для экспоненциальных" << endl;
    cout << "  - Пространственная сложность: O(n) для стека вызовов" << endl;
    cout << "  - Плюсы: простота, элегантность кода" << endl;
    cout << "  - Минусы: риск переполнения стека, накладные расходы" << endl;

    cout << "\nИтеративные алгоритмы:" << endl;
    cout << "  - Временная сложность: O(n) в большинстве случаев" << endl;
    cout << "  - Пространственная сложность: O(1) для простых, O(n) для обхода" << endl;
    cout << "  - Плюсы: эффективность по памяти, нет риска переполнения стека" << endl;
    cout << "  - Минусы: более сложная реализация для рекурсивных структур" << endl;

    cout << "\n================================================================" << endl;
    cout << "Программа завершена. Нажмите Enter для выхода..." << endl;
    cin.get();

    return 0;
}