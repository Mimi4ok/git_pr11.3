#include "pch.h"
#include "CppUnitTest.h"
#include "../gitpr11.3/gitpr11.3.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace StudentUnitTests
{
    TEST_CLASS(StudentUnitTests)
    {
    public:

        TEST_METHOD(TestAllFives)
        {
            // Студент з усіма п'ятірками
            Student s1 = { "Petrov", "P.P.", {5, 5, 5, 5, 5} };
            Assert::IsTrue(allFives(s1));

            // Студент з однією четвіркою
            Student s2 = { "Ivanov", "I.I.", {5, 4, 5, 5, 5} };
            Assert::IsFalse(allFives(s2));

            // Студент з трійками
            Student s3 = { "Sidorov", "S.S.", {3, 3, 3, 3, 3} };
            Assert::IsFalse(allFives(s3));

            // Студент з двійками та п’ятірками
            Student s4 = { "Shevchenko", "S.S.", {5, 2, 5, 2, 5} };
            Assert::IsFalse(allFives(s4));
        }
    };
}
