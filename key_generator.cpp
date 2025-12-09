#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <limits>

using namespace std;

mt19937_64 rng(random_device{}());

vector<int> primes500;

long long nod(long long a, long long b) {
    long long t;
    while (b != 0) {
        t = b;
        b = a % b;
        a = t;
    }
    return a;
}

long long fustPow(long long base, long long exp, long long mod) {
    long long res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1) res = (__int128)res * base % mod;
        base = (__int128)base * base % mod;
        exp /= 2;
    }
    return res;
}

void sieveOfEratosthenes(int limit) {
    primes500.clear();
    vector<bool> is_prime(limit + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int p = 2; p * p <= limit; p++) {
        if (is_prime[p]) {
            for (int i = p * p; i <= limit; i += p)
                is_prime[i] = false;
        }
    }
    for (int p = 2; p <= limit; p++) {
        if (is_prime[p]) {
            primes500.push_back(p);
        }
    }
}

bool millerTest(long long n, int t) {
    if (n <= 1 || n % 2 == 0) return false;
    if (n == 2 || n == 3) return true;

    //разложение на простые множители
    vector<long long> q_factors;
    long long temp = n - 1;
    for (int p : primes500) {
        if (p > temp) break;
        if (temp % p == 0) {
            q_factors.push_back(p);
            while (temp % p == 0) temp /= p;
        }
    }
    if (temp > 1) q_factors.push_back(temp);
    vector<long long> aj_list;
    // 1. t случайных a_j: 1 < a_j < n
    for (int i = 0; i < t; ++i) {
        long long aj = 2 + rng() % (n - 3);
        aj_list.push_back(aj);
        // 2. проверка aj^(n-1) mod n == 1
        if (fustPow(aj, n - 1, n) != 1) {
            return false; // n составное
        }
    }
    // 3.для каждого qi
    bool all_one = true;
    for (long long qi : q_factors) {
        // 3.1проверка aj^((n-1)/qi) mod n == 1
        for (auto aj :aj_list){
            if (fustPow(aj, (n - 1) / qi, n) != 1) {
                all_one = false;
                break; //следующий qi
            }
        }
    }
    if (all_one) {
        // вероятно, n – составное число
        return false;
    }
    // 4. n – простое число
    return true;
}

long long generateWithMiller(int bitLength) {
    if (bitLength < 2) {
        // Невозможно сгенерировать простое число с длиной менее 2 бит
        return -1;
    }
    long long lower_bound = 1LL << (bitLength - 1);
    long long upper_bound = (1LL << bitLength) - 1;

    while (true) {
        // m = q1^a1 * q2^a2 * ... * qk^ak
        long long m = 1;
        int used_primes = 0;
        while (2 * m + 1 < lower_bound) {
            int idx = rng() % primes500.size();
            int alpha = 1 + rng() % 3; // случайная степень 1..3
            for (int j = 0; j < alpha; ++j) {
                m *= primes500[idx];
            }
            used_primes++;
            if (used_primes > 10) break; // ограничение на количество множителей
        }
        long long n = 2 * m + 1;
        if (n > upper_bound) continue;

        if (millerTest(n, 5)) {
            return n;
        }
    }
}

extern "C" void run() {
    system("clear");
    cout << "========== Генерация ключей RSA ==========" << endl;
    
    int bit_len;
    cout << "Введите желаемую битовую длину для простых чисел: ";
    cin >> bit_len;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (bit_len > 16 || bit_len < 8) {
        cout << "Ошибка: битовая длина должна быть в диапазоне 8-16" << endl;
        cout << "Нажмите Enter для возврата в меню...";
        cin.get();
        return;
    }
    
    cout << "Генерация новой пары ключей p, q и e с длиной " << bit_len << " бит..." << endl;

    sieveOfEratosthenes(500);
    long long p = 0;
    long long q = 0;

    while (p == q) {
        p = generateWithMiller(bit_len);
        q = generateWithMiller(bit_len);
    }
    const uint64_t phi = (p - 1) * (q - 1);
    
    uint64_t e;
    while (true) {
        e = 3 + rng() % (phi - 3);
        if (nod(e, phi) == 1) {
            break;
        }
    }

    cout << "Сгенерированные ключи (p, q, e): " << p << " " << q << " " << e << endl;

    ofstream key_file("keys.dat", ios::binary);
    if (key_file) {
        key_file.write(reinterpret_cast<const char*>(&p), sizeof(p));
        key_file.write(reinterpret_cast<const char*>(&q), sizeof(q));
        key_file.write(reinterpret_cast<const char*>(&e), sizeof(e));
        key_file.close();
        cout << "Ключи сохранены в файл keys.dat" << endl;
    } else {
        cerr << "Ошибка: не удалось сохранить ключи в файл." << endl;
    }

    cout << "--------------------------------" << endl;
    cout << "Нажмите Enter для возврата в меню...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

extern "C" const char* get_menu_name() {
    return "Генератор ключей RSA";
}

extern "C" const char* get_menu_info() {
    return "Генерирует и сохраняет новую пару ключей p, q и e для шифра RSA с заданной битовой длиной.";
}
