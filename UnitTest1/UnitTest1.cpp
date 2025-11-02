#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_7.11.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab711Tests 
{
	TEST_CLASS(CalcRec_Tests) 
	{
	public:

		TEST_METHOD(TestCalcRec_WithKnownMatrix)
		{
			const int testRowCount = 4;
			const int testColCount = 4;

			int** Z = new int* [testRowCount];
			AllocateRowsRec(Z, testRowCount, testColCount); 

			Z[0][0] = 10; Z[0][1] = 5; Z[0][2] = 20; Z[0][3] = 1;
			Z[1][0] = 8;  Z[1][1] = 1; Z[1][2] = 1;  Z[1][3] = 1;
			Z[2][0] = 30; Z[2][1] = 1; Z[2][2] = 40; Z[2][3] = 7;
			Z[3][0] = 1;  Z[3][1] = 1; Z[3][2] = 1;  Z[3][3] = 1;

			int expectedSum = 100; 
			int expectedCount = 4;

			int actualSum = 0;
			int actualCount = 0;

			CalcRec(Z, testRowCount, testColCount, actualCount, actualSum);

			Assert::AreEqual(expectedCount, actualCount);
			Assert::AreEqual(expectedSum, actualSum);

			Assert::AreEqual(0, Z[0][0]);
			Assert::AreEqual(0, Z[0][2]);
			Assert::AreEqual(0, Z[2][0]);
			Assert::AreEqual(0, Z[2][2]);

			Assert::AreEqual(5, Z[0][1]);
			Assert::AreEqual(8, Z[1][0]);
			Assert::AreEqual(7, Z[2][3]);

			DeleteMatrixRec(Z, testRowCount);
		}
	};
}
