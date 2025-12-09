#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <filesystem>

using namespace std;
vector<vector<int>> invert_key(const vector<vector<int>>& key);


const int N = 256;

const vector<vector<int>> KEY = {
    {3, 3},
    {2, 5}
};

const vector<vector<int>> INV_KEY = invert_key(KEY);

vector<vector<int>> invert_key(const vector<vector<int>>& key) {
    int a = key[0][0], b = key[0][1], c = key[1][0], d = key[1][1];
    int det = a * d - b * c;
    det = (det % N + N) % N;

    //обратное число к det по модулю N
    int det_inv = -1;
    for (int i = 1; i < N; ++i) {
        if ((det * i) % N == 1) {
            det_inv = i;
            break;
        }
    }
    if (det_inv == -1) cout << ("Матрица не обратима!");

    vector<vector<int>> inv(2, vector<int>(2));
    inv[0][0] = (d * det_inv) % N;
    inv[0][1] = ((-b + N) * det_inv) % N;
    inv[1][0] = ((-c + N) * det_inv) % N;
    inv[1][1] = (a * det_inv) % N;
    return inv;
}

vector<int> mat_mult(const vector<vector<int>>& mat, const vector<int>& vec) {
    vector<int> res(2);
    res[0] = (mat[0][0] * vec[0] + mat[0][1] * vec[1]) % N;
    res[1] = (mat[1][0] * vec[0] + mat[1][1] * vec[1]) % N;
    return res;
}

string hill_process(const string& text, bool encrypt) {
    const auto& matrix = encrypt ? KEY : INV_KEY;
    string result;
    string input = text;
    if (input.size() % 2 != 0) input += ' '; // дополнить до четного
    for (size_t i = 0; i < input.size(); i += 2) {
        vector<int> block = { (unsigned char)input[i], (unsigned char)input[i+1] };
        auto enc_block = mat_mult(matrix, block);
        result += (char)enc_block[0];
        result += (char)enc_block[1];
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
    string result = hill_process(text, encrypt);

    filesystem::path p(path);
    string suffix = encrypt ? "_enc" : "_dec";
    string out_path = p.parent_path().string() + "/" + p.stem().string() + suffix + p.extension().string();

    ofstream fout(out_path, ios::binary);
    fout.write(result.data(), result.size());
    fout.close();

    cout << "Результат сохранен в: " << out_path << endl;
}


extern "C" const char* get_menu_name() {
    return "Шифр Хилла";
}

extern "C" const char* get_menu_info() {
    return "Шифрует/дешифрует текст или файл с помощью шифра Хилла ";
}

extern "C" void run() {
    while (true){
        system("clear");
        cout << "========== Шифр Хилла ==========" << endl;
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
        cout << "========== Шифр Хилла ==========" << endl;
        cout << "Введите текст или путь к файлу:" << endl << "> ";
        string input;
        getline(cin, input);

        if (!input.empty() && input[0] == '/') {
            process_file(input, encrypt);
        } else {
            string result = hill_process(input, encrypt);
            cout << "Результат:" << endl;
            cout << result << endl;
        }
        cout << "--------------------------------" << endl;
        cout << "Нажмите Enter для возврата в меню...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
