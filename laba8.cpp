#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

const int N = 10;
const int SIZE_A = 5;
const int SIZE_B = 4;

struct Node {
    int data;
    Node* prev;
    Node* next;
};

void swapRefPtr(int& a, int* b) {                       //int& a — ссылка на целое число        //int* b — указатель на целое число
    int temp = a;
    a = *b;
    *b = temp;
}

double g(int d, int t) {
    const double a = 3.14;
    return a / static_cast<double>(d) + t;
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(static_cast<unsigned>(time(nullptr)));

    cout << "=== ЛАБОРАТОРНАЯ РАБОТА №8 ===\n";
    cout << "С++: Данные. Указатели и массивы\n";
    cout << "1 — Упр. 1 (n и m)\n";
    cout << "2 — Упр. 2.2 (ссылка + указатель)\n";
    cout << "3 — Упр. 3.1 (4 способа arr[i] = i*i)\n";
    cout << "4 — Упр. 3.2 (слияние массивов)\n";
    cout << "5 — Упр. 4 (двусвязный список)\n";
    cout << "0 — Выход\n";
    cout << "> ";

    int choice;
    while (cin >> choice && choice != 0) {
        cout << "\n" << string(60, '-') << "\n";

        switch (choice) {
        case 1: {
            cout << "УПРАЖНЕНИЕ 1: n и m\n";
            cout << "n = 10\n";
            cout << "m = " << fixed << setprecision(4) << g(123, 456) << "\n";
            break;
        }

        case 2: {
            int x = 10, y = 20;
            cout << "УПРАЖНЕНИЕ 2: Ссылка и указатель\n";
            cout << "До: x=" << x << ", y=" << y << endl;
            swapRefPtr(x, &y);
            cout << "После: x=" << x << ", y=" << y << endl;
            break;
        }

        case 3: {
            cout << "УПРАЖНЕНИЕ 3: 4 способа arr[i] = i*i\n";
            int arr1[N];                                                //Статический массив + индексная адресация
            for (int i = 0; i < N; ++i) arr1[i] = i * i;
            for (int i = 0; i < N; ++i) cout << arr1[i] << " ";
            cout << endl;

            int arr2[N];                                                //Статический массив + адресация через указатель
            int* p2 = arr2;
            for (int i = 0; i < N; ++i) *(p2 + i) = i * i;              //p2 это адрес начало массива 
            for (int i = 0; i < N; ++i) cout << *(p2 + i) << " ";
            cout << endl;

            int* arr3 = new int[N];       //(new int)выделения памяти     // Динамический массив + индексная адресация
            for (int i = 0; i < N; ++i) arr3[i] = i * i;
            for (int i = 0; i < N; ++i) cout << arr3[i] << " ";
            cout << endl;
            delete[] arr3;

            int* arr4 = new int[N];                                        //Динамический массив + адресация через указатель
            int* p4 = arr4;
            for (int i = 0; i < N; ++i) *(p4 + i) = i * i;
            for (int i = 0; i < N; ++i) cout << *(p4 + i) << " ";
            cout << endl;
            delete[] arr4;
            break;
        }

        case 4: {
            cout << "УПРАЖНЕНИЕ 4: Слияние массивов\n";
            int* a = new int[SIZE_A] {1, 3, 5, 7, 9};
            int* b = new int[SIZE_B] {2, 4, 6, 8};
            int* c = new int[SIZE_A + SIZE_B];

            int i = 0, j = 0, k = 0;
            while (i < SIZE_A && j < SIZE_B) {
                if (a[i] <= b[j]) {
                    c[k] = a[i];
                    i++; k++;
                }
                else {
                    *(c + k) = b[j];
                    j++; k++;
                }
            }
            while (i < SIZE_A) { c[k] = a[i]; i++; k++; }
            while (j < SIZE_B) { *(c + k) = b[j]; j++; k++; }

            for (int idx = 0; idx < SIZE_A + SIZE_B; ++idx)
                cout << c[idx] << " ";
            cout << endl;

            delete[] a; delete[] b; delete[] c;
            break;
        }

        case 5: {
            cout << "УПРАЖНЕНИЕ 5: Двусвязный список\n";
            Node* head = new Node{ 1, nullptr, nullptr };
            Node* curr = head;

            for (int i = 2; i <= N; ++i) {
                Node* newNode = new Node{ i, curr, nullptr };
                curr->next = newNode;
                curr = newNode;
            }

            curr = head;
            while (curr) {
                cout << curr->data << " ";
                curr = curr->next;
            }
            cout << endl;

            curr = head;
            while (curr->next) curr = curr->next;
            while (curr) {
                cout << curr->data << " ";
                curr = curr->prev;
            }
            cout << endl;

            while (head) {
                Node* next = head->next;
                delete head;
                head = next;
            }
            break;
        }

        default:
            cout << "Неверный выбор.\n";
            break;
        }

        cout << "\nВведите номер задания (0 — выход): ";
    }

    cout << "\nРабота завершена.\n";
    return 0;
}