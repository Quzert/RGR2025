#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <filesystem>

using namespace std;


const int N = 256;
int shift = 23;

string caesar_process(const string& text, bool encrypt) {
    string result;
    int actual_shift = encrypt ? shift : -shift;
    actual_shift = (actual_shift % N + N) % N;
    for (auto letter : text) {
        if ((unsigned char)letter < 0 || (unsigned char)letter >= N) {
            cout << "Недопустимый символ в тексте. Поддерживаются только символы ASCII." << endl;
            return "";
        }
        char shifted = (char)((((unsigned char)letter + actual_shift) % N + N) % N);
        result += shifted;
    }
    return result;
}

void process_file(const string& path, bool encrypt) {
    ifstream file(path, ios::binary);
    if (!file) {
        cout << "Ошибка открытия файла: " << path << endl;
        return;
    }
    vector<char> data((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();

    string text(data.begin(), data.end());
    string result = caesar_process(text, encrypt);

    filesystem::path p(path);
    string suffix = encrypt ? "_enc" : "_dec";
    string out_path = p.parent_path().string() + "/" + p.stem().string() + suffix + p.extension().string();

    ofstream fout(out_path, ios::binary);
    fout.write(result.data(), result.size());
    fout.close();

    cout << "Результат сохранен в: " << out_path << endl;
}

extern "C" const char* get_menu_name() {
    return "Шифр Цезаря";
}

extern "C" const char* get_menu_info() {
    return "Шифрует/дешифрует текст или файл с помощью шифра Цезаря ";
}

extern "C" void run() {
    while (true){
        system("clear");
        cout << "========== Шифр Цезаря ==========" << endl;
        cout << "1| Шифровать" << endl;
        cout << "2| Дешифровать" << endl;
        cout << "--------------------------------" << endl;
        cout << "0. Назад" << endl;
        cout << "--------------------------------" << endl;
        cout << "> ";
        string command;
        getline(cin, command);
        bool encrypt;

        if (command == "0") break;
        if (command == "1" ) {
            encrypt = true;
        } else if (command == "2") {
            encrypt = false;
        } else {
            cout << "Неверная команда. Попробуйте снова.\n";
            cout << "Нажмите Enter для возврата в меню...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        system("clear");
        cout << "========== Шифр Цезаря ==========" << endl;
        cout << "Введите текст или путь к файлу:" << endl << "> ";
        string input;
        getline(cin, input);

        if (!input.empty() && input[0] == '/') {
            process_file(input, encrypt);
        } else {
            auto result = caesar_process(input, encrypt);
            cout << "Результат:" << endl;
            cout << result << endl;
        }
        cout << "--------------------------------" << endl;
        cout << "Нажмите Enter для возврата в меню...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
