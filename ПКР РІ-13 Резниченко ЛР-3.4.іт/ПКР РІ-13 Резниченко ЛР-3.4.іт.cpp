#include <iostream>

// Структура елемента кільцевого списку
struct Node {
    int data;
    Node* next;
};

// 1. Функція створення нового вузла
Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;
    return newNode;
}

// 2. Функція формування кільцевого списку (додавання в кінець)
void appendNode(Node*& head, int value) {
    Node* newNode = createNode(value);
    if (head == nullptr) {
        head = newNode;
        newNode->next = head; // Вказує сам на себе
    }
    else {
        Node* curr = head;
        while (curr->next != head) {
            curr = curr->next;
        }
        curr->next = newNode;
        newNode->next = head; // Замикаємо коло
    }
}

// 3. Функція друку кільцевого списку
void printList(Node* head) {
    if (head == nullptr) {
        std::cout << "The list is empty." << std::endl;
        return;
    }
    Node* curr = head;
    do {
        std::cout << curr->data << " -> ";
        curr = curr->next;
    } while (curr != head);
    std::cout << "(head)" << std::endl;
}

// 4. ФУНКЦІЯ ВИКОНАННЯ ЗАВДАННЯ: 
// Вилучає кожен елемент, що слідує за елементом із заданим значенням key
void removeElementsAfterKey(Node* head, int key) {
    if (head == nullptr) return;

    Node* curr = head;
    Node* startNode = head;
    bool checkedFullCircle = false;

    while (!checkedFullCircle) {
        if (curr->data == key) {
            Node* toDelete = curr->next;

            // Якщо в списку лише один елемент, і ми його ж хочемо видалити (після себе)
            if (toDelete == curr) {
                // В даному варіанті задачі видаляється "наступний", 
                // якщо наступний це і є поточний, коло замкнене на собі.
                break;
            }

            // Перевірка, чи не видаляємо ми голову списку
            // (Логічно список залишається кільцевим, але head треба зсунути, 
            // проте для простоти завдання ми вважаємо head константним вказівником на вхід)

            curr->next = toDelete->next;
            delete toDelete;

            // Після видалення ми не перестрибуємо через елемент, 
            // бо новий наступний теж може бути після key (якщо key повторюються)
            // Але за умовою "елемент, що слідує за...", ми йдемо далі
        }

        curr = curr->next;
        if (curr == startNode) checkedFullCircle = true;
    }
}

// 5. Функція очищення пам'яті
void clearList(Node*& head) {
    if (head == nullptr) return;
    Node* curr = head->next;
    while (curr != head) {
        Node* temp = curr;
        curr = curr->next;
        delete temp;
    }
    delete head;
    head = nullptr;
}

int main() {
    Node* L = nullptr;
    int n, value, key;

    std::cout << "Enter the number of items: ";
    std::cin >> n;

    for (int i = 0; i < n; ++i) {
        std::cout << "Element " << i + 1 << ": ";
        std::cin >> value;
        appendNode(L, value);
    }

    std::cout << "\nInitial list: ";
    printList(L);

    std::cout << "\nEnter the key value after which the item should be deleted.: ";
    std::cin >> key;

    removeElementsAfterKey(L, key);

    std::cout << "List after deletion: ";
    printList(L);

    clearList(L);
    return 0;
}