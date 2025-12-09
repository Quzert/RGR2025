#include <iostream>
#include <filesystem>
#include <vector>
#include <string>
#include <dlfcn.h>
#include <limits>


using namespace std;

namespace fs = filesystem;

typedef const char* (*StrFunc)();

typedef void (*RunFunc)();

struct MenuItem {
    string name;
    string info;
    void* handle;
    RunFunc run_function;
};

vector<MenuItem> menu_items;
bool infoNeeded = false;

void clear_menu_items() {
    for (const auto& item : menu_items) {
        if (item.handle) dlclose(item.handle);
    }
    menu_items.clear();
}

void display_menu(){
    system("clear");
    cout << "========== Главное Меню ==========" << endl;
    for (size_t i = 0; i < menu_items.size(); ++i) {
        cout << i + 1 << "| ";
        if (infoNeeded) {
            cout << menu_items[i].info << " | ";
        }
        cout << menu_items[i].name << endl;
    }
    cout << "----------------------------------" << endl;
    cout << "u. Обновить меню (перезагрузить .so)" << endl;
    cout << "i. Переключить отображение информации о пункте" << endl;
    cout << "0. Выход" << endl;
    cout << "----------------------------------" << endl;
    cout << "> ";
}

void load_menu_items() {
    clear_menu_items();
    cout << "Обновление меню... Поиск .so файлов..." << endl;
    // /usr/lib/CipherProject
    string path = "/usr/lib/CipherProject";
    for (const auto& item : fs::directory_iterator(path)){
        cout << "Найден файл: " << item.path().filename() << endl;
        if (item.path().extension() == ".so") {
            void* handl = dlopen(item.path().c_str(), RTLD_LAZY);
            if (!handl) {
                cerr << "Ошибка загрузки библиотеки: " << dlerror() << endl;
                continue;
            }
            StrFunc name = (StrFunc)dlsym(handl, "get_menu_name");
            StrFunc info = (StrFunc)dlsym(handl, "get_menu_info");
            RunFunc run = (RunFunc)dlsym(handl, "run");
            if (!name || !run) {
                cerr << "Ошибка загрузки функций из библиотеки: " << dlerror() << endl;
                dlclose(handl);
                continue;
            }
            string infoStr = info ? info() : "";
            cout << "Добавление пункта меню: " << name() << endl;
            menu_items.push_back({ name(), infoStr, handl, run });
            
        }
    }
}

int main() {

    for (int i = 0 ; i < 3; ++i) {
        system("clear");
        cout << "Введите пароль для доступа к меню: " << endl;
        cout << "> ";
        string password;
        getline(cin, password);
        if (password == "0000") {
            break;
        } else {
            cout << "Неверный пароль. Попробуйте снова." << endl;
            cout << "Нажмите Enter для продолжения...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (i == 2) {
                cout << "Превышено количество попыток. Выход." << endl;
                return 1;
            }
        }
    }
    load_menu_items();
    string input;
    while (true) {
        display_menu();
        getline(cin, input);
        if (input == "0") {
            break;
        } else if (input == "u") {
            load_menu_items();
        } else if (input == "i") {
            infoNeeded = !infoNeeded;
        } else {
            try {
                size_t choice = stoi(input);
                if (choice >= 1 && choice <= menu_items.size()) {
                    menu_items[choice - 1].run_function();
                } else {
                    cout << "Неверный выбор. Пожалуйста, попробуйте снова." << endl;
                    cout << "Нажмите Enter для продолжения...";
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            } catch (const invalid_argument&) {
                cout << "Неверный ввод. Пожалуйста, введите номер пункта." << endl;
                cout << "Нажмите Enter для продолжения...";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }
    return 0;
}