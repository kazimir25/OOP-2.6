#include "pch.h"
#include "CppUnitTest.h"
#include "C:\Users\speed\source\repos\OOP 2.6\Triad.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest26
{
	TEST_CLASS(UnitTest26)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			Triad t1(5, 3, 7);
			Triad t2(5, 3, 9);
			Assert::IsTrue(t1 == t1);
			Assert::IsFalse(t1 == t2);
			Assert::IsTrue(t1 != t2);
			Assert::IsFalse(t1 != t1);
			Assert::IsTrue(t1 < t2);
			Assert::IsFalse(t2 < t1);
			Assert::IsTrue(t2 > t1);
			Assert::IsFalse(t1 > t2);
			Assert::IsTrue(t1 <= t2);
			Assert::IsTrue(t1 <= t1);
			Assert::IsFalse(t2 <= t1);
			Assert::IsTrue(t2 >= t1);
			Assert::IsTrue(t1 >= t1);
			Assert::IsFalse(t1 >= t2);
		}
	};
}
