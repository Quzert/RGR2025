#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <filesystem>
#include <random>
#include <limits>
#include <sstream>
#include <iomanip>

using namespace std;

static bool keys_loaded = false;
static uint64_t p_key = 0;
static uint64_t q_key = 0;
static uint64_t e_key = 0;

string bytes_to_hex(const string& bytes) {
    stringstream hex_stream;
    hex_stream << hex << setfill('0');
    for (unsigned char byte : bytes) {
        hex_stream << setw(2) << static_cast<int>(byte);
    }
    return hex_stream.str();
}

string hex_to_bytes(const string& hex) {
    string bytes;
    for (size_t i = 0; i < hex.length(); i += 2) {
        string byte_string = hex.substr(i, 2);
        char byte = (char)strtol(byte_string.c_str(), nullptr, 16);
        bytes.push_back(byte);
    }
    return bytes;
}

void load_keys() {
    ifstream key_file("keys.dat", ios::binary);
    if (key_file) {
        key_file.read(reinterpret_cast<char*>(&p_key), sizeof(p_key));
        key_file.read(reinterpret_cast<char*>(&q_key), sizeof(q_key));
        key_file.read(reinterpret_cast<char*>(&e_key), sizeof(e_key));
        key_file.close();
        if (p_key != 0 && q_key != 0 && e_key != 0) {
            cout << "Ключи (p, q, e) загружены: (" << p_key << ", " << q_key << ", " << e_key << ")" << endl;
            keys_loaded = true;
        } else {
            cout << "Файл с ключами поврежден или пуст." << endl;
            keys_loaded = false;
            p_key = 0; q_key = 0; e_key = 0;
        }
    } else {
        cout << "Файл с ключами не найден. Сгенерируйте или введите ключи." << endl;
        keys_loaded = false;
        p_key = 0; q_key = 0; e_key = 0;
    }
}

void save_keys() {
    ofstream key_file("keys.dat", ios::binary);
    if (key_file) {
        key_file.write(reinterpret_cast<const char*>(&p_key), sizeof(p_key));
        key_file.write(reinterpret_cast<const char*>(&q_key), sizeof(q_key));
        key_file.write(reinterpret_cast<const char*>(&e_key), sizeof(e_key));
        key_file.close();
        cout << "Ключи обновлены и сохранены в файл." << endl;
        keys_loaded = true;
    } else {
        cerr << "Ошибка: не удалось сохранить ключи в файл." << endl;
        keys_loaded = false;
    }
}

static uint64_t mod_pow(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = (__int128)result * base % mod;
        base = (__int128)base * base % mod;
        exp >>= 1;
    }
    return result;
}

long long nod(long long a, long long b, long long &x, long long &y) {
    if (a == 0) {
        x = 0;
        y = 1;
        return b;
    }
    long long x1, y1;
    long long gcd = nod(b % a, a, x1, y1);
    x = y1 - (b / a) * x1;
    y = x1;
    return gcd;
}

string RSA_process(const string& text, bool encrypt, bool is_file) {
    if (!keys_loaded) {
        cout << "Ключи не загружены. Пожалуйста, сгенерируйте или введите ключи." << endl;
        return "";
    }

    const uint64_t n_rsa = p_key * q_key;
    const uint64_t phi = (p_key - 1) * (q_key - 1);

    string result;

    if (encrypt) {
        string binary_result;
        for (unsigned char ch : text) {
            uint64_t m = (uint64_t)ch;
            uint32_t c = mod_pow(m, e_key, n_rsa);
            binary_result.append(reinterpret_cast<const char*>(&c), sizeof(c));
        }
        result = is_file ? binary_result : bytes_to_hex(binary_result);
    } else {
        string text_to_process = is_file ? text : hex_to_bytes(text);
        
        if (text_to_process.size() % sizeof(uint32_t) != 0) {
            cout << "Неверный формат зашифрованных данных." << endl;
            return "";
        }

        long long x, y;
        nod(e_key, phi, x, y);
        const uint64_t d = (x % (long long)phi + (long long)phi) % (long long)phi;
        
        for (size_t i = 0; i < text_to_process.size(); i += sizeof(uint32_t)) {
            uint32_t c = *reinterpret_cast<const uint32_t*>(text_to_process.data() + i);
            uint64_t m = mod_pow(c, d, n_rsa);
            result.push_back((char)((unsigned char)m));
        }
    }
    return result;
}

void process_file(const string& path, bool encrypt) {
    ifstream file(path, ios::binary);
    if (!file) {
        cout << "Ошибка открытия файла: " << path << endl;
        return;
    }
    string text((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();

    string result = RSA_process(text, encrypt, true);

    filesystem::path p(path);
    string suffix = encrypt ? "_enc" : "_dec";
    string out_path = p.parent_path().string() + "/" + p.stem().string() + suffix + p.extension().string();

    ofstream fout(out_path, ios::binary);
    fout.write(result.data(), result.size());
    fout.close();

    cout << "Результат сохранен в: " << out_path << endl;
}

void manual_key_entry() {
    cout << "Введите новые значения для p, q и e: ";
    cin >> p_key >> q_key >> e_key;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
    save_keys();
}

extern "C" const char* get_menu_name() { return "Шифр RSA"; }
extern "C" const char* get_menu_info() { return "Шифрует/дешифрует текст или файл с помощью шифра RSA."; }

extern "C" void run() {
    load_keys();
    while (true) {
        system("clear");
        cout << "========== Шифр RSA ==========" << endl;
        
        if (keys_loaded) {
            cout << "1| Шифровать" << endl;
            cout << "2| Дешифровать" << endl;
        } else {
            cout << "Ключи не загружены. Пожалуйста, сгенерируйте или введите их." << endl;
        }
        cout << "--------------------------------" << endl;
        cout << "k. Ввести новые ключи" << endl;
        cout << "0. Назад" << endl;
        cout << "--------------------------------" << endl;
        if(keys_loaded) cout << "Текущие ключи (p,q,e): (" << p_key << "," << q_key << "," << e_key << ")" << endl;
        cout << "> ";
        
        string command;
        getline(cin, command);

        if (command == "0") {
            break;
        } else if (command == "k") {
            manual_key_entry();
            cout << "Нажмите Enter для продолжения...";
            cin.get();
            continue;
        } else if (keys_loaded && (command == "1" || command == "2")) {
            bool encrypt = (command == "1");
            system("clear");
            cout << "========== Шифр RSA (" << (encrypt ? "Шифрование" : "Дешифрование") << ") ==========" << endl;
            cout << "Введите текст или путь к файлу:" << endl << "> ";
            string input;
            getline(cin, input);

            bool is_file = !input.empty() && (input[0] == '/' || input[0] == '.');
            
            if (is_file) {
                process_file(input, encrypt);
            } else {
                string result = RSA_process(input, encrypt, false);
                cout << "Результат:" << endl;
                cout << result << endl;
            }
            cout << "--------------------------------" << endl;
            cout << "Нажмите Enter для возврата в меню...";
            cin.get();
        } else {
            cout << "Неверная команда. Попробуйте снова." << endl;
            cout << "Нажмите Enter для продолжения...";
            cin.get();
        }
    }
}
