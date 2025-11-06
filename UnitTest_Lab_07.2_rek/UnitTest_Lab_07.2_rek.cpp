#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_07.2_rek/Lab_07.2_rek.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab072rek
{
	TEST_CLASS(UnitTestLab072rek)
	{
	public:
		
        TEST_METHOD(TestSwapMaxMin)
        {
            const int rowCount = 3;
            const int colCount = 5;

            int** a = new int* [rowCount];
            for (int i = 0; i < rowCount; i++)
                a[i] = new int[colCount];

            a[0][0] = 35; a[0][1] = 20; a[0][2] = 5;  a[0][3] = 30; a[0][4] = 1;
            a[1][0] = 15; a[1][1] = 10; a[1][2] = 10; a[1][3] = 20; a[1][4] = 2;
            a[2][0] = 35; a[2][1] = 15; a[2][2] = 20; a[2][3] = 10; a[2][4] = 3;

            swapMaxMin(a, rowCount, colCount, 1);

            Assert::AreEqual(35, a[0][0]);
            Assert::AreEqual(5, a[0][2]);
            Assert::AreEqual(15, a[1][0]);
            Assert::AreEqual(10, a[1][1]);
            Assert::AreEqual(35, a[2][0]);

            for (int i = 0; i < rowCount; i++)
                delete[] a[i];
            delete[] a;
        }
	};
}
