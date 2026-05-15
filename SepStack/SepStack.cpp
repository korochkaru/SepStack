#include <iostream>

using namespace std;

struct Node {
    int data;
    Node* next;
};

void push(Node*& top, int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = top;
    top = newNode;
}

int pop(Node*& top) {
    if (top == nullptr) return 0;
    Node* temp = top;
    int value = temp->data;
    top = top->next;
    delete temp;
    return value;
}

void printStack(Node* top) {
    if (top == nullptr) {
        cout << "Стек пуст" << endl;
        return;
    }
    Node* current = top;
    while (current != nullptr) {
        cout << current->data << " -> ";
        current = current->next;
    }
    cout << "NULL" << endl;
}

void clearStack(Node*& top) {
    while (top != nullptr) {
        pop(top);
    }
}

void processTask(Node* mainStack) {
    if (mainStack == nullptr) {
        cout << "Сначала заполните стек" << endl;
        return;
    }

    Node* posStack = nullptr;
    Node* negStack = nullptr;

    Node* current = mainStack;
    while (current != nullptr) {
        if (current->data >= 0) push(posStack, current->data);
        else push(negStack, current->data);
        current = current->next;
    }

    auto calculateAndShow = [](Node* top, const string& name) {
        cout << "--- " << name << " ---" << endl;
        if (top == nullptr) {
            cout << "Элементов нету\n" << endl;
            return;
        }
        printStack(top);

        long sum = 0;
        int count = 0;
        int maxVal = top->data;

        Node* temp = top;
        while (temp != nullptr) {
            sum += temp->data;
            if (temp->data > maxVal) maxVal = temp->data;
            count++;
            temp = temp->next;
        }

        cout << "Сумма: " << sum << endl;
        cout << "Среднее значение: " << (double)sum / count << endl;
        cout << "Максимальный элемент: " << maxVal << "\n" << endl;
        };

    calculateAndShow(posStack, "Стек положительных чисел");
    calculateAndShow(negStack, "Стек отрицательных чисел");
    clearStack(posStack);
    clearStack(negStack);
}

int main() {
    setlocale(LC_ALL, "Russian");
    Node* myStack = nullptr;
    int choice, val;

    do {
        cout << "---Меню---\n1. Добавить элемент\n2. Удалить элемент\n3. Вывести стек\n4. Выполнить задание\n0. Выход\n------\n";
        cout << "Выберите действие: ";
        cin >> choice;
        cout << "\n";

        switch (choice) {
        case 1:
            cout << "Введите целое число: ";
            cin >> val;
            push(myStack, val);
            break;
        case 2:
            if (myStack) cout << "Удален элемент: " << pop(myStack) << endl;
            else cout << "Стек и так пуст" << endl;
            break;
        case 3:
            cout << "Текущий стек: ";
            printStack(myStack);
            break;
        case 4:
            processTask(myStack);
            break;
        case 0:
            clearStack(myStack);
            cout << "Пока" << endl;
            break;
        default:
            cout << "Вам был дан список." << endl;
        }
    } while (choice != 0);

    return 0;
}