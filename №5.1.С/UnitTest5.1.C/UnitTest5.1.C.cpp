#include "pch.h"
#include "CppUnitTest.h"
#include "../№5.1.С/Rational.h"   // Замініть на назву вашої папки
#include "../№5.1.С/Rational.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace RationalTests
{
    TEST_CLASS(RationalTests)
    {
    public:

        // 1. Тест конструктора та ініціалізації рядком (Вимога 5.1.С)
        TEST_METHOD(TestStringConstructor)
        {
            RationalPublic r("3/4");
            Assert::AreEqual(3, r.GetA());
            Assert::AreEqual(4, r.GetB());
        }

        // 2. Тест автоматичного скорочення (Reduce)
        TEST_METHOD(TestReduction)
        {
            RationalPublic r(2, 4);
            Assert::AreEqual(1, r.GetA());
            Assert::AreEqual(2, r.GetB());
        }

        // 3. Тест стандартного винятку (Передача за значенням)
        TEST_METHOD(TestStandardException_SetB)
        {
            auto func = [] {
                RationalPublic r;
                r.SetB(0); // Має кинути std::invalid_argument
                };
            Assert::ExpectException<std::invalid_argument>(func);
        }

        // 4. Тест винятку-нащадка (Передача за посиланням)
        TEST_METHOD(TestDerivedException_Constructor)
        {
            auto func = [] {
                RationalPublic r(5, 0); // Має кинути RationalException
                };
            Assert::ExpectException<RationalException>(func);
        }

        // 5. Тест власного винятку (Передача за вказівником через div)
        TEST_METHOD(TestCustomException_Pointer)
        {
            RationalPublic r1(1, 2);
            RationalPublic rZero(0, 1); // Чисельник 0 зробить ділення неможливим

            bool caught = false;
            try {
                div(r1, rZero);
            }
            catch (CustomException* e) {
                caught = true;
                Assert::IsNotNull(e);
                delete e; // Очищення пам'яті
            }
            Assert::IsTrue(caught, L"CustomException* was not caught!");
        }

        // 6. Тест операцій інкременту (Вимога варіанта 16)
        TEST_METHOD(TestIncrements)
        {
            RationalPublic r(1, 2);

            // Префіксний ++ (змінює чисельник)
            ++r;
            Assert::AreEqual(2, r.GetA());

            // Постфіксний ++ (змінює знаменник за логікою реалізації в .cpp)
            r++;
            Assert::AreEqual(3, r.GetB());
        }
    };
}
