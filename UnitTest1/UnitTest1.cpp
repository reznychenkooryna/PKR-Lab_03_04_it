#include "pch.h"
#include "CppUnitTest.h"
#include "../ПКР РІ-13 Резниченко ЛР-3.4.іт/ПКР РІ-13 Резниченко ЛР-3.4.іт.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
        // Тест 1: Звичайне видалення елемента всередині списку
        TEST_METHOD(TestRemoveAfterKeyNormal)
        {
            Node* head = nullptr;
            // Створюємо коло: 1 -> 2 -> 3 -> 4
            appendNode(head, 1);
            appendNode(head, 2);
            appendNode(head, 3);
            appendNode(head, 4);

            // Видалити після "2" (має видалити "3")
            removeElementsAfterKey(head, 2);

            // Перевірка: 1 -> 2 -> 4
            Assert::AreEqual(2, head->next->data);
            Assert::AreEqual(4, head->next->next->data);
            Assert::AreEqual(1, head->next->next->next->data); // Кільце замкнене

            clearList(head);
        }
        // Тест 2: Випадок, коли ключ не знайдено
        TEST_METHOD(TestKeyNotFound)
        {
            Node* head = nullptr;
            appendNode(head, 1);
            appendNode(head, 2);

            // Шукаємо ключ "5", якого немає
            removeElementsAfterKey(head, 5);

            // Список має залишитися без змін: 1 -> 2 -> 1
            Assert::AreEqual(1, head->data);
            Assert::AreEqual(2, head->next->data);
            Assert::AreEqual(1, head->next->next->data);

            clearList(head);
        }
	};
}
