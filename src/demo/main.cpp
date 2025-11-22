#include <iostream>
#include <string>
#include <limits>
#include "containers/stack.h"
#include "memory/dynamic_memory_resource.h"

struct person {
    std::string name;
    int age;
    double salary;
    
    person(const std::string& n = "", int a = 0, double s = 0.0) 
        : name(n), age(a), salary(s) {}
    
    friend std::ostream& operator<<(std::ostream& os, const person& p) {
        return os << "Person{name: " << p.name << ", age: " << p.age 
                  << ", salary: " << p.salary << "}";
    }
    
    friend std::istream& operator>>(std::istream& is, person& p) {
        std::cout << "Введите имя: ";
        is >> p.name;
        std::cout << "Введите возраст: ";
        is >> p.age;
        std::cout << "Введите зарплату: ";
        is >> p.salary;
        return is;
    }
};

void clear_input() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

template<typename T>
void interactive_stack_demo(const std::string& type_name) {
    dynamic_memory_resource mr;
    stack<T> test_stack(&mr);
    
    std::cout << "\nИнтерактивный режим для типа: " << type_name << " " << std::endl;
    
    while (true) {
        std::cout << "\nТекущее состояние стека:" << std::endl;
        std::cout << "Размер: " << test_stack.size() << std::endl;
        std::cout << "Пуст: " << (test_stack.empty() ? "да" : "нет") << std::endl;
        
        if (!test_stack.empty()) {
            std::cout << "Верхний элемент: " << test_stack.top() << std::endl;
            std::cout << "Содержимое (сверху вниз): ";
            for (const auto& item : test_stack) {
                std::cout << item << " ";
            }
            std::cout << std::endl;
        }
        
        std::cout << "\nВыберите действие:" << std::endl;
        std::cout << "1 - Добавить элемент" << std::endl;
        std::cout << "2 - Удалить верхний элемент" << std::endl;
        std::cout << "3 - Очистить стек" << std::endl;
        std::cout << "4 - Создать элемент на месте" << std::endl;
        std::cout << "0 - Вернуться в главное меню" << std::endl;
        std::cout << "Ваш выбор: ";
        
        int choice;
        std::cin >> choice;
        clear_input();
        
        if (choice == 0) break;
        
        try {
            switch (choice) {
                case 1: {
                    T value;
                    if constexpr (std::is_same_v<T, person>) {
                        std::cout << "Введите данные для Person:" << std::endl;
                        std::cin >> value;
                        clear_input();
                    } else {
                        std::cout << "Введите значение: ";
                        std::cin >> value;
                        clear_input();
                    }
                    test_stack.push(value);
                    std::cout << "Элемент добавлен!" << std::endl;
                    break;
                }
                case 2: {
                    if (test_stack.empty()) {
                        std::cout << "Стек пуст!" << std::endl;
                    } else {
                        test_stack.pop();
                        std::cout << "Верхний элемент удален!" << std::endl;
                    }
                    break;
                }
                case 3: {
                    test_stack.clear();
                    std::cout << "Стек очищен!" << std::endl;
                    break;
                }
                case 4: {
                    if constexpr (std::is_same_v<T, int>) {
                        int value;
                        std::cout << "Введите целое число: ";
                        std::cin >> value;
                        clear_input();
                        test_stack.emplace(value);
                    } else if constexpr (std::is_same_v<T, person>) {
                        std::string name;
                        int age;
                        double salary;
                        std::cout << "Создание Person на месте:" << std::endl;
                        std::cout << "Введите имя: ";
                        std::cin >> name;
                        std::cout << "Введите возраст: ";
                        std::cin >> age;
                        std::cout << "Введите зарплату: ";
                        std::cin >> salary;
                        clear_input();
                        test_stack.emplace(name, age, salary);
                    } else {
                        std::cout << "Emplace не поддерживается для этого типа" << std::endl;
                        break;
                    }
                    std::cout << "Элемент создан на месте!" << std::endl;
                    break;
                }
                default:
                    std::cout << "Неверный выбор!" << std::endl;
            }
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
    }
}

void automatic_demo() {
    std::cout << "\n Автоматическая демонстрация " << std::endl;
    
    std::cout << "\n Демонстрация с int " << std::endl;
    dynamic_memory_resource mr1;
    stack<int> int_stack(&mr1);
    
    for (int i = 1; i <= 5; ++i) {
        int_stack.push(i * 10);
        std::cout << "Добавлен: " << int_stack.top() << std::endl;
    }
    
    std::cout << "Содержимое стека: ";
    for (const auto& item : int_stack) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
    
    std::cout << "\n Демонстрация с Person " << std::endl;
    dynamic_memory_resource mr2;
    stack<person> person_stack(&mr2);
    
    person_stack.emplace("Анна", 25, 50000.0);
    person_stack.emplace("Борис", 30, 60000.0);
    person_stack.emplace("Виктор", 35, 70000.0);
    
    std::cout << "Содержимое стека:" << std::endl;
    for (const auto& p : person_stack) {
        std::cout << "  " << p << std::endl;
    }
}

void memory_demo() {
    std::cout << "\n Демонстрация работы с памятью " << std::endl;
    
    dynamic_memory_resource mr;
    stack<int> test_stack(&mr);
    
    std::cout << "Демонстрация выделения и освобождения памяти..." << std::endl;
    for (int i = 0; i < 5; ++i) {
        test_stack.push(i + 100);
        std::cout << "Выделена память для: " << test_stack.top() << std::endl;
        
        test_stack.pop();
        std::cout << "Память освобождена" << std::endl;
    }
    
    std::cout << "Память успешно переиспользуется!" << std::endl;
}

int main() {
    std::cout << " Лабораторная работа 05: Стек с кастомным аллокатором " << std::endl;
    std::cout << "Интерактивная демонстрация" << std::endl;
    
    while (true) {
        std::cout << "\n ГЛАВНОЕ МЕНЮ " << std::endl;
        std::cout << "1 - Интерактивная работа с int" << std::endl;
        std::cout << "2 - Интерактивная работа с Person" << std::endl;
        std::cout << "3 - Автоматическая демонстрация" << std::endl;
        std::cout << "4 - Демонстрация работы с памятью" << std::endl;
        std::cout << "5 - Запуск тестов" << std::endl;
        std::cout << "0 - Выход" << std::endl;
        std::cout << "Ваш выбор: ";
        
        int choice;
        std::cin >> choice;
        clear_input();
        
        switch (choice) {
            case 1:
                interactive_stack_demo<int>("int");
                break;
            case 2:
                interactive_stack_demo<person>("Person");
                break;
            case 3:
                automatic_demo();
                break;
            case 4:
                memory_demo();
                break;
            case 5:
                std::cout << "\nЗапуск unit-тестов..." << std::endl;
                system("./lab05_tests");
                break;
            case 0:
                std::cout << "До свидания!" << std::endl;
                return 0;
            default:
                std::cout << "Неверный выбор!" << std::endl;
        }
    }
    
    return 0;
}