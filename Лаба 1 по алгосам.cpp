#define NOMINMAX
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <limits>
#include <string>
#include <cctype>
#include <cmath>

using namespace std;

void clearStream() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) break;
        cout << "Ошибка: введите целое число.\n";
        clearStream();
    }
    clearStream();
    return value;
}

// Динамический массив

int* createRandomArr(int length) {
    if (length <= 0) {
        return nullptr;
    }

    int* arr = new int[length];
    for (int i = 0; i < length; i++) {
        arr[i] = rand() % 100;
    }

    return arr;
}

int* createHandArr(int& length, int flag = -1) {
    int input;
    int arrSize = 1;
    length = 0;
    int* arr = new int[arrSize];

    cout << "Вводите значения от 0 до 99, закончите ввод значением " << flag << "\n";

    while (true) {
        if (!(cin >> input)) {
            cout << "Ошибка ввода.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }

        if (input == flag) break;

        if (input < 0 || input > 99) {
            cout << "Элемент не удовлетворяет условию!\n";
            break;
        }

        if (length == arrSize) {
            arrSize *= 2;
            int* newArr = new int[arrSize];
            for (int i = 0; i < length; ++i)
                newArr[i] = arr[i];
            delete[] arr;
            arr = newArr;
        }

        arr[length++] = input;
    }

    if (length > 0) {
        int* finalArr = new int[length];
        for (int i = 0; i < length; ++i)
            finalArr[i] = arr[i];
        delete[] arr;
        return finalArr;
    }
    else {
        delete[] arr;
        return nullptr;
    }
}

void swapArr(int* arr, int firstIndex, int secondIndex, int length) {
    if (arr == nullptr) {
        cout << "Массив пуст\n";
        return;
    }

    if (firstIndex < 0 || firstIndex >= length || secondIndex < 0 || secondIndex >= length) {
        cout << "Такого(их) элемента(ов) не существует";
        return;
    }

    swap(arr[firstIndex], arr[secondIndex]);
    return;
}

int* delArrIndex(int* arr, int index, int& length) {
    if (arr == nullptr) {
        cout << "Массив пуст\n";
        return arr;
    }

    if (index < 0 || index >= length) {
        cout << "Такого элемента не существует";
        return arr;
    }

    int* newArr = new int[length - 1];
    for (int i = 0; i < index; i++) {
        newArr[i] = arr[i];
    }
    for (int i = index; i < length - 1; i++) {
        newArr[i] = arr[i + 1];
    }
    delete[] arr;
    --length;
    return newArr;
}

int* delArrValue(int* arr, int value, int& length) {
    if (arr == nullptr) {
        cout << "Массив пуст\n";
        return arr;
    }

    int index = -1;
    for (int i = 0; i < length; i++) {
        if (arr[i] == value) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "Такого элемента в массиве нет" << endl;
        return arr;
    }

    return delArrIndex(arr, index, length);
}

void showArrIndex(int* arr, int index, int length) {
    if (arr == nullptr) {
        cout << "Массив пуст\n";
        return;
    }

    if (index < 0 || index >= length) {
        cout << "Такого элемента не существует";
        return;
    }

    cout << "Элемент с индексом " << index << ": " << arr[index] << endl;
}

void showArrValue(int* arr, int value, int length) {
    if (arr == nullptr) {
        cout << "Массив пуст\n";
        return;
    }

    int index = -1;
    for (int i = 0; i < length; i++) {
        if (arr[i] == value) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "Такого элемента в массиве нет" << endl;
        return;
    }

    cout << "Число " << value << " найдено по индексу: " << index << endl;
}

int* insertArr(int* arr, int index, int value, int& length) {
    if (arr == nullptr) {
        cout << "Массив пуст\n";
        return arr;
    }

    if (index < 0 || index > length) {
        cout << "Индекс вне допустимых границ";
        return arr;
    }

    int* newArr = new int[length + 1];

    for (int i = 0; i < index; i++) {
        newArr[i] = arr[i];
    }

    newArr[index] = value;

    for (int i = index; i < length; i++) {
        newArr[i + 1] = arr[i];
    }

    delete[] arr;
    ++length;
    return newArr;
}

void printArr(int* arr, int length) {
    if (arr == nullptr) {
        cout << "Массив пуст\n";
        return;
    }

    for (int i = 0; i < length; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void arrMenu() {
    int* arr = nullptr;
    int length = 0;

    while (true) {
        system("cls");
        cout << "1. Создать массив (случайно)\n";
        cout << "2. Создать массив (вручную)\n";
        cout << "3. Вставка элемента\n";
        cout << "4. Удаление по индексу\n";
        cout << "5. Удаление по значению\n";
        cout << "6. Обмен двух элементов\n";
        cout << "7. Получить элемент по индексу\n";
        cout << "8. Получить элемент по значению\n";
        cout << "9. Вывести массив\n";
        cout << "0. Вернуться в главное меню\n";
        int choice = readInt("Выберите действие: ");

        switch (choice) {
        case 1: {
            system("cls");
            int n = readInt("Введите размер массива: ");
            arr = createRandomArr(n);
            length = n;
            cout << "Массив создан." << endl;
            system("pause");
            system("cls");
            break;
        }
        case 2: {
            system("cls");
            arr = createHandArr(length);
            cout << "Массив создан." << endl;
            system("pause");
            system("cls");
            break;
        }
        case 3: {
            system("cls");
            if (!arr || length == 0) { cout << "Массив пуст.\n"; break; }
            printArr(arr, length);
            int index = readInt("Индекс вставки: ");
            int value = readInt("Значение (0-99): ");
            arr = insertArr(arr, index, value, length);
            printArr(arr, length);
            system("pause");
            system("cls");
            break;
        }
        case 4: {
            system("cls");
            if (!arr || length == 0) { cout << "Массив пуст.\n"; break; }
            printArr(arr, length);
            int index = readInt("Индекс удаления: ");
            arr = delArrIndex(arr, index, length);
            printArr(arr, length);
            system("pause");
            system("cls");
            break;
        }
        case 5: {
            system("cls");
            if (!arr || length == 0) { cout << "Массив пуст.\n"; break; }
            printArr(arr, length);
            int value = readInt("Значение для удаления: ");
            arr = delArrValue(arr, value, length);
            printArr(arr, length);
            system("pause");
            system("cls");
            break;
        }
        case 6: {
            system("cls");
            if (!arr || length == 0) { cout << "Массив пуст.\n"; break; }
            printArr(arr, length);
            int i1 = readInt("Первый индекс: ");
            int i2 = readInt("Второй индекс: ");
            swapArr(arr, i1, i2, length);
            printArr(arr, length);
            system("pause");
            system("cls");
            break;
        }
        case 7: {
            system("cls");
            if (!arr || length == 0) { cout << "Массив пуст.\n"; break; }
            printArr(arr, length);
            int index = readInt("Индекс: ");
            showArrIndex(arr, index, length);
            system("pause");
            system("cls");
            break;
        }
        case 8: {
            system("cls");
            if (!arr || length == 0) { cout << "Массив пуст.\n"; break; }
            printArr(arr, length);
            int value = readInt("Значение: ");
            showArrValue(arr, value, length);
            system("pause");
            system("cls");
            break;
        }
        case 9: {
            system("cls");
            printArr(arr, length);
            system("pause");
            system("cls");
            break;
        }
        case 0: {
            system("cls");
            delete[] arr;
            arr = nullptr;
            length = 0;
            system("pause");
            system("cls");
            return;
        }
        default: {
            system("cls");
            cout << "Неверный выбор. Попробуйте снова.\n";
            system("pause");
            system("cls");
        }
        }
    }
}

// Двусвязный список

struct Node {
    int value;
    Node* prev;
    Node* next;
};

Node* createRandomList(int n) {
    if (n <= 0) {
        return nullptr;
    }

    Node* head = new Node{ rand() % 100, nullptr, nullptr };
    Node* tail = head;

    for (int i = 1; i < n; i++) {
        Node* newNode = new Node{ rand() % 100, tail, nullptr };
        tail->next = newNode;
        tail = newNode;
    }
    return head;
}

Node* createHandList(int& size, int flag = -1) {
    size = 0;
    Node* head = nullptr;
    Node* tail = nullptr;

    cout << "Вводите значения от 0 до 99, закончите ввод значением " << flag << endl;

    while (true) {
        int input;

        if (!(cin >> input)) {
            cout << "Ошибка ввода.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }

        if (input == flag) break;

        if (input < 0 || input > 99) {
            cout << "Элемент не удовлетворяет условию!\n";
            break;
        }

        Node* newNode = new Node{ input, tail, nullptr };
        if (head == nullptr) {
            head = newNode;
        }
        else {
            tail->next = newNode;
        }
        tail = newNode;
        ++size;
    }
    return head;
}

void swapList(Node* head, int size, int firstIndex, int secondIndex) {
    if (head == nullptr || size <= 0) {
        cout << "Список пуст.\n";
        return;
    }
    if (firstIndex < 0 || firstIndex >= size || secondIndex < 0 || secondIndex >= size) {
        cout << "Индекс вне границ списка.\n";
        return;
    }
    if (firstIndex == secondIndex) return;

    Node* firstNode = head;
    for (int i = 0; i < firstIndex; i++) {
        firstNode = firstNode->next;
    }

    Node* secondNode = head;
    for (int i = 0; i < secondIndex; i++) {
        secondNode = secondNode->next;
    }

    swap(firstNode->value, secondNode->value);
}

Node* delListIndex(Node*& head, int& size, int index) {
    if (head == nullptr || size <= 0) {
        cout << "Список пуст.\n";
        return head;
    }
    if (index < 0 || index >= size) {
        cout << "Индекс вне границ списка.\n";
        return head;
    }

    Node* delNode = head;
    for (int i = 0; i < index; i++) {
        delNode = delNode->next;
    }

    if (delNode->prev != nullptr) {
        delNode->prev->next = delNode->next;
    }
    else {
        head = delNode->next;
    }

    if (delNode->next != nullptr) {
        delNode->next->prev = delNode->prev;
    }

    delete delNode;
    --size;
    return head;
}

Node* delListValue(Node*& head, int& size, int value) {
    if (head == nullptr || size <= 0) {
        cout << "Список пуст.\n";
        return head;
    }

    Node* delNode = head;
    int index = 0;
    while (delNode != nullptr && delNode->value != value) {
        delNode = delNode->next;
        ++index;
    }
    if (delNode == nullptr) {
        cout << "Значение не найдено.\n";
        return head;
    }
    return delListIndex(head, size, index);
}

void showListIndex(Node* head, int size, int index) {
    if (head == nullptr || size <= 0) {
        cout << "Cписок пуст.\n";
        return;
    }
    if (index < 0 || index >= size) {
        cout << "Индекс вне границ списка.\n";
        return;
    }

    Node* current = head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    cout << "Элемент с индексом " << index << ": " << current->value << endl;
}

void showListValue(Node* head, int size, int value) {
    if (head == nullptr || size <= 0) {
        cout << "Cписок пуст.\n";
        return;
    }

    Node* current = head;
    for (int i = 0; i < size; i++) {
        if (current->value == value) {
            cout << "Число " << value << " найдено по индексу: " << i << endl;
            return;
        }
        current = current->next;
    }

    cout << "Такого числа нет в списке" << endl;
}

Node* insertList(Node*& head, int& size, int index, int value) {
    if (head == nullptr && size == 0) {
        if (index != 0) {
            cout << "Список пуст, вставка возможна только на позицию 0" << endl;
            return head;
        }
        head = new Node{ value, nullptr, nullptr };
        size = 1;
        return head;
    }

    if (index < 0 || index > size) {
        cout << "Индекс вне границ списка.\n";
        return head;
    }

    if (index == 0) {
        Node* newNode = new Node{ value, nullptr, head };
        head->prev = newNode;
        head = newNode;
        ++size;
        return head;
    }

    if (index == size) {
        Node* tail = head;
        while (tail->next != nullptr) { tail = tail->next; }
        Node* newNode = new Node{ value, tail, nullptr };
        tail->next = newNode;
        tail = newNode;
        ++size;
        return head;
    }

    Node* current = head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    Node* newNode = new Node{ value, current->prev, current };
    if (current->prev != nullptr) {
        current->prev->next = newNode;
    }
    current->prev = newNode;
    ++size;
    return head;
}

void printList(Node* head, int size) {
    if (head == nullptr || size <= 0) {
        cout << "Cписок пуст.\n";
        return;
    }

    Node* current = head;
    while (current != nullptr) {
        cout << current->value;
        if (current->next != nullptr) cout << " ";
        current = current->next;
    }
    cout << endl;
}

void listMenu() {
    Node* head = nullptr;
    int size = 0;

    while (true) {
        system("cls");
        cout << "1. Создать список (случайно)\n";
        cout << "2. Создать список (вручную)\n";
        cout << "3. Вставка элемента\n";
        cout << "4. Удаление по индексу\n";
        cout << "5. Удаление по значению\n";
        cout << "6. Обмен двух элементов\n";
        cout << "7. Получить элемент по индексу\n";
        cout << "8. Получить элемент по значению\n";
        cout << "9. Вывести список\n";
        cout << "0. Вернуться в главное меню\n";
        int choice = readInt("Выберите действие: ");

        switch (choice) {
        case 1: {
            system("cls");
            int n = readInt("Введите размер списка: ");
            if (head) {
                while (head) {
                    Node* temp = head;
                    head = head->next;
                    delete temp;
                }
                size = 0;
            }

            head = createRandomList(n);
            size = n;
            cout << "Список создан." << endl;
            system("pause");
            system("cls");
            break;
        }
        case 2: {
            system("cls");
            if (head) {
                while (head) {
                    Node* temp = head;
                    head = head->next;
                    delete temp;
                }
                size = 0;
            }

            head = createHandList(size);
            cout << "Список создан." << endl;
            system("pause");
            system("cls");
            break;
        }
        case 3: {
            system("cls");
            if (!head) { cout << "Список не создан.\n"; break; }
            printList(head, size);
            int index = readInt("Индекс вставки: ");
            int value = readInt("Значение (0-99): ");
            head = insertList(head, size, index, value);
            printList(head, size);
            system("pause");
            system("cls");
            break;
        }
        case 4: {
            system("cls");
            if (!head || size == 0) { cout << "Список пуст.\n"; break; }
            printList(head, size);
            int index = readInt("Индекс удаления: ");
            head = delListIndex(head, size, index);
            printList(head, size);
            system("pause");
            system("cls");
            break;
        }
        case 5: {
            system("cls");
            if (!head || size == 0) { cout << "Список пуст.\n"; break; }
            printList(head, size);
            int value = readInt("Значение для удаления: ");
            head = delListValue(head, size, value);
            printList(head, size);
            system("pause");
            system("cls");
            break;
        }
        case 6: {
            system("cls");
            if (!head || size == 0) { cout << "Список пуст.\n"; break; }
            printList(head, size);
            int i1 = readInt("Первый индекс: ");
            int i2 = readInt("Второй индекс: ");
            swapList(head, size, i1, i2);
            printList(head, size);
            system("pause");
            system("cls");
            break;
        }
        case 7: {
            system("cls");
            if (!head || size == 0) { cout << "Список пуст.\n"; break; }
            printList(head, size);
            int index = readInt("Индекс: ");
            showListIndex(head, size, index);
            system("pause");
            system("cls");
            break;
        }
        case 8: {
            system("cls");
            if (!head || size == 0) { cout << "Список пуст.\n"; break; }
            printList(head, size);
            int value = readInt("Значение: ");
            showListValue(head, size, value);
            system("pause");
            system("cls");
            break;
        }
        case 9: {
            system("cls");
            printList(head, size);
            system("pause");
            system("cls");
            break;
        }
        case 0: {
            system("cls");
            while (head) {
                Node* temp = head;
                head = head->next;
                delete temp;
            }
            system("pause");
            system("cls");
            return;
        }
        default: {
            system("cls");
            cout << "Неверный выбор. Попробуйте снова.\n";
            system("pause");
            system("cls");
        }
        }
    }
}

// Обратная польская нотация

struct numStack {
    double data;
    numStack* next;
};

bool isEmptyNumber(numStack* stack) {
    return stack == nullptr;
}

int sizeNumber(numStack* head) {
    int count = 0;
    while (head) {
        count++;
        head = head->next;
    }
    return count;
}

void pushNumber(numStack*& stack, double value) {
    numStack* newNode = new numStack;

    newNode->data = value;
    newNode->next = stack;

    stack = newNode;
}

void popNumber(numStack*& stack) {
    if (isEmptyNumber(stack)) return;

    numStack* temp = stack;
    stack = stack->next;

    delete temp;
}

double topNumber(numStack* stack) {
    if (isEmptyNumber(stack)) return 0.0;

    return stack->data;
}

void clearNumber(numStack*& stack) {
    while (!isEmptyNumber(stack)) popNumber(stack);
}

void printNumbers(numStack* stack) {
    numStack* temp = stack;

    while (temp) {
        cout << temp->data << ' ';
        temp = temp->next;
    }
}

struct Operation {
    char data;
    Operation* next;
};

bool isEmptyOp(Operation* stack) {
    return stack == nullptr;
}

void pushOp(Operation*& stack, char op) {
    Operation* newNode = new Operation;

    newNode->data = op;
    newNode->next = stack;

    stack = newNode;
}

void popOp(Operation*& stack) {
    if (isEmptyOp(stack)) return;

    Operation* temp = stack;

    stack = stack->next;

    delete temp;
}

char topOp(Operation* stack) {
    if (isEmptyOp(stack)) return '\0';

    return stack->data;
}

void clearOp(Operation*& stack) {
    while (!isEmptyOp(stack)) popOp(stack);
}

void printOp(Operation* stack) {
    Operation* temp = stack;

    while (temp) {
        cout << temp->data;
        temp = temp->next;
    }
}

bool isOperator(char a) {
    return a == '+' || a == '-' || a == '*' || a == '/' || a == '%' || a == '^';
}

struct variable {
    char name;
    double value;
    bool used;
};

void initVariables(variable vars[], int& count, string& expr) {
    for (int i = 0; i < count; ++i) vars[i].used = false;
    count = 0;
    for (int i = 0; i < expr.length(); ++i) {
        char c = expr[i];
        if (isalpha(c) && c != 'S' && c != 'C') {
            bool found = false;
            for (int j = 0; j < count; ++j) {
                if (vars[j].name == c) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                vars[count].name = c;
                vars[count].used = true;
                cout << "Введите значение переменной " << c << ": ";
                cin >> vars[count].value;
                count++;
            }
        }
    }
}

double getVariable(variable vars[], int count, char name) {
    for (int i = 0; i < count; ++i)
        if (vars[i].name == name) return vars[i].value;
    return 0.0;
}

int priority(char op) {
    switch (op) {
    case '+':
    case '-':
        return 1;

    case '*':
    case '/':
    case '%':
        return 2;

    case '^':
        return 3;

    case '(':
    case ')':
        return 0;

    default: return -1;
    }
}

bool validateInfix(const string& expr) {
    int paren = 0;
    bool expectOperand = true;
    for (int i = 0; i < expr.length(); ++i) {
        char c = expr[i];
        if (c == ' ') continue;
        if (c == 'S' || c == 'C') {
            if (!expectOperand) return false;
            int j = i + 1;
            while (j < expr.length() && expr[j] == ' ') j++;
            if (j >= expr.length() || expr[j] != '(') return false;
        }
        else if (c == '(') {
            if (!expectOperand) return false;
            ++paren;
        }
        else if (c == ')') {
            if (expectOperand) return false;
            --paren;
            if (paren < 0) return false;
            expectOperand = false;
        }
        else if (isOperator(c)) {
            if (expectOperand) return false;
            expectOperand = true;
        }
        else if (isdigit(c) || c == '.') {
            if (!expectOperand) return false;
            expectOperand = false;
            bool hasDot = (c == '.');
            while (i + 1 < expr.length() && (isdigit(expr[i + 1]) || expr[i + 1] == '.')) {
                if (expr[i + 1] == '.') {
                    if (hasDot) return false;
                    hasDot = true;
                }
                ++i;
            }
        }
        else if (isalpha(c) && c != 'S' && c != 'C') {
            if (!expectOperand) return false;
            expectOperand = false;
        }
        else return false;
    }
    return !expectOperand && paren == 0;
}

bool validatePostfix(const string& expr) {
    int stackSize = 0;
    for (int i = 0; i < expr.length(); ++i) {
        char c = expr[i];
        if (c == ' ') continue;
        if (isdigit(c) || c == '.') {
            ++stackSize;
            bool hasDot = (c == '.');
            while (i + 1 < expr.length() && (isdigit(expr[i + 1]) || expr[i + 1] == '.')) {
                if (expr[i + 1] == '.') {
                    if (hasDot) return false;
                    hasDot = true;
                }
                ++i;
            }
        }
        else if (isalpha(c) && c != 'S' && c != 'C') ++stackSize;
        else if (c == 'S' || c == 'C') {
            if (stackSize < 1) return false;
        }
        else if (isOperator(c)) {
            if (stackSize < 2) return false;
            --stackSize;
        }
        else return false;
    }
    return stackSize == 1;
}

string replaceFunctions(string s) {
    string result;
    for (size_t i = 0; i < s.length(); ++i) {
        if (i + 2 < s.length() && s.substr(i, 3) == "sin") {
            result += 'S';
            i += 2;
        }
        else if (i + 2 < s.length() && s.substr(i, 3) == "cos") {
            result += 'C';
            i += 2;
        }
        else {
            result += s[i];
        }
    }
    return result;
}

string exprToRPN(string expr, bool showSteps) {
    Operation* stack = nullptr;
    string result;

    for (int i = 0; i < expr.length(); i++) {
        char curr = expr[i];

        if (showSteps) cout << "Текущий символ: " << curr << endl;

        if (curr == ' ') continue;

        if (isdigit(curr) || curr == '.') {
            while (i < expr.length() && (isdigit(expr[i]) || expr[i] == '.')) {
                result += expr[i++];
            }
            result += ' ';
            i--;
        }
        else if (isalpha(curr) && curr != 'S' && curr != 'C') {
            result += curr;
            result += ' ';
        }
        else if (curr == 'S' || curr == 'C') {
            pushOp(stack, curr);
        }
        else if (curr == '(') {
            pushOp(stack, curr);
        }
        else if (curr == ')') {
            while (!isEmptyOp(stack) && topOp(stack) != '(') {
                result += topOp(stack);
                result += ' ';

                popOp(stack);
            }
            if (!isEmptyOp(stack)) popOp(stack);
            if (!isEmptyOp(stack) && (topOp(stack) == 'S' || topOp(stack) == 'C')) {
                result += topOp(stack);
                result += ' ';
                popOp(stack);
            }
        }
        else if (isOperator(curr)) {
            while (!isEmptyOp(stack) && topOp(stack) != '(' && (priority(topOp(stack)) > priority(curr) || (priority(topOp(stack)) == priority(curr) && curr != '^'))) {
                result += topOp(stack);
                result += ' ';

                popOp(stack);
            }
            pushOp(stack, curr);
        }

        if (showSteps) {
            cout << "Стек операторов: ";
            printOp(stack);
            cout << "\nВыходная строка: " << result << "\n---------------------\n";
        }
    }

    while (!isEmptyOp(stack)) {
        result += topOp(stack);
        result += ' ';

        popOp(stack);
    }
    clearOp(stack);
    if (showSteps) cout << "Полученное выражение: " << result << endl;

    return result;
}

double evaluateRPN(string& rpn, variable vars[], int varCount) {
    numStack* stack = nullptr;

    for (int i = 0; i < rpn.length(); i++) {
        char curr = rpn[i];

        if (curr == ' ') continue;

        if (isdigit(curr) || curr == '.') {
            string numStr;
            while (i < rpn.length() && (isdigit(rpn[i]) || rpn[i] == '.')) {
                numStr += rpn[i++];
            }
            i--;
            double num = stod(numStr);
            pushNumber(stack, num);
            cout << "Записываем " << num << endl;
        }
        else if (curr == 'S' || curr == 'C') {
            if (sizeNumber(stack) < 1) {
                cout << "Недостаточно операндов для " << curr << "\n";
                clearNumber(stack);
                return 0.0;
            }
            double a = topNumber(stack); popNumber(stack);
            double res;
            if (curr == 'S') {
                res = sin(a);
                cout << "sin(" << a << ") = " << res << "\n";
            }
            else {
                res = cos(a);
                cout << "cos(" << a << ") = " << res << "\n";
            }
            pushNumber(stack, res);
        }
        else if (isalpha(curr)) {
            double value = getVariable(vars, varCount, curr);
            pushNumber(stack, value);
            cout << "Записываем " << curr << " = " << value << "\n";
        }
        else if (isOperator(curr)) {
            if (sizeNumber(stack) < 2) {
                cout << "Недостаточно операндов для " << curr << "\n";
                clearNumber(stack);
                return 0.0;
            }

            double a = topNumber(stack); popNumber(stack);
            double b = topNumber(stack); popNumber(stack);
            double res;

            switch (curr) {
            case '+': res = b + a; break;
            case '-': res = b - a; break;
            case '*': res = b * a; break;
            case '/':
                if (fabs(a) < 1e-12) { cout << "Ошибка: деление на 0\n"; clearNumber(stack); return 0.0; }
                res = b / a; break;
            case '%':
                if (fabs(a) < 1e-12) { cout << "Ошибка: деление на 0\n"; clearNumber(stack); return 0.0; }
                res = fmod(b, a);
                break;
            case '^': res = pow(b, a); break;
            }
            cout << b << " " << curr << " " << a << " = " << res << "\n";
            pushNumber(stack, res);
        }
        cout << "Стек: ";
        printNumbers(stack);
        cout << "\n";
    }
    if (sizeNumber(stack) != 1) {
        cout << "Ошибка: некорректное выражение (лишние операнды)\n";
        clearNumber(stack);
        return 0.0;
    }

    double result = topNumber(stack);
    clearNumber(stack);
    return result;
}

string RPNtoExpr(string& rpn) {
    string stack[30];
    int top = -1;

    for (int i = 0; i < rpn.length(); ++i) {
        char curr = rpn[i];

        if (curr == ' ') continue;

        if (isdigit(curr) || curr == '.') {
            string num;
            while (i < rpn.length() && (isdigit(rpn[i]) || rpn[i] == '.')) {
                num += rpn[i++];
            }
            i--;
            stack[++top] = num;
        }
        else if (curr == 'S' || curr == 'C') {
            if (top < 0) return "Ошибка в выражении";
            string operand = stack[top--];
            string expr = (curr == 'S' ? "sin(" : "cos(") + operand + ")";
            stack[++top] = expr;
        }
        else if (isalpha(curr)) {
            stack[++top] = string(1, curr);
        }
        else if (isOperator(curr)) {
            if (top < 1) {
                return "Ошибка в выражении";
            }
            string right = stack[top--];
            string left = stack[top--];
            string expr = "(" + left + " " + curr + " " + right + ")";
            stack[++top] = expr;
        }
    }

    if (top != 0) return "Ошибка";

    string result = stack[0];

    if (result.front() == '(' && result.back() == ')') {
        result = result.substr(1, result.length() - 2);
    }

    return result;
}

void RPNMenu() {
    string expr, notation;
    bool haveExpr = false, haveNotation = false;
    variable vars[30];
    int varCount = 0;

    while (true) {
        system("cls");
        cout << "1. Ввод выражения\n";
        cout << "2. Просмотр выражения и нотации\n";
        cout << "3. Пошаговое преобразование\n";
        cout << "4. Вычисление\n";
        cout << "5. Ввести нотацию\n";
        cout << "0. Назад\n";
        int subChoice = readInt("Выбор: ");

        if (subChoice == 0) break;

        switch (subChoice) {
        case 1: {
            system("cls");
            cout << "Введите выражение: ";
            getline(cin, expr);

            string clean;
            for (size_t i = 0; i < expr.size(); ++i)
                if (expr[i] != ' ') clean += expr[i];
            expr = clean;

            expr = replaceFunctions(expr);

            if (!validateInfix(expr)) {
                cout << "Некорректное выражение!\n";
                haveExpr = false;
                haveNotation = false;
            }
            else {
                cout << "Выражение корректно.\n";
                initVariables(vars, varCount, expr);
                notation = exprToRPN(expr, false);
                haveExpr = true;
                haveNotation = true;
            }
            cout << "\nНажмите Enter...";
            cin.get();
            break;
        }

        case 2: {
            system("cls");
            if (!haveExpr) {
                cout << "Выражение не введено.\n";
            }
            else {
                cout << "Исходное: " << expr << "\n";
                cout << "Нотация: " << notation << "\n";
            }
            cout << "\nНажмите Enter...";
            cin.get();
            break;
        }
        case 3: {
            system("cls");
            if (!haveExpr) {
                cout << "Выражение не введено.\n";
            }
            else {
                exprToRPN(expr, true);
            }
            cout << "\nНажмите Enter...";
            cin.get();
            break;
        }

        case 4: {
            system("cls");
            if (!haveNotation) {
                cout << "Сначала выполните преобразование.\n";
            }
            else {
                if (!validatePostfix(notation)) {
                    cout << "Ошибка: некорректная постфиксная запись!\n";
                }
                else {
                    cout << fixed << setprecision(6);
                    double res = evaluateRPN(notation, vars, varCount);
                    cout << "Результат: " << res << "\n";
                }
            }
            cout << "\nНажмите Enter...";
            cin.get();
            break;
        }
        case 5: {
            system("cls");
            cout << "Введите ОПН: ";
            string postfixExpr;
            getline(cin, postfixExpr);

            postfixExpr = replaceFunctions(postfixExpr);

            if (!validatePostfix(postfixExpr)) {
                cout << "Некорректная запись!\n";
            }
            else {
                initVariables(vars, varCount, postfixExpr);
                string infix = RPNtoExpr(postfixExpr);
                cout << "Выражение: " << infix << "\n";
                cout << fixed << setprecision(6);
                double res = evaluateRPN(postfixExpr, vars, varCount);
                cout << "Результат: " << res << "\n";
            }
            cout << "\nНажмите Enter...";
            cin.get();
            break;
        }
        default: {
            system("cls");
            cout << "Неверный выбор. Попробуйте снова.\n";
            system("pause");
            system("cls");
        }
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(static_cast<unsigned>(time(nullptr)));

    while (true) {
        system("cls");
        cout << "1) Работа с двусвязным списком\n";
        cout << "2) Работа с динамическим массивом\n";
        cout << "3) Обратная польская нотация\n";
        cout << "0) Выход из программы\n";
        int choice = readInt("Ваш выбор: ");

        switch (choice) {
        case 1: listMenu(); break;
        case 2: arrMenu(); break;
        case 3: RPNMenu(); break;
        case 0: return 0;
        default: cout << "Неверный выбор.\n";
        }
        system("pause");
        system("cls");
    }
}