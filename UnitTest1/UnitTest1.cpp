#include "pch.h"
#include "CppUnitTest.h"
#include "../lr_9.1_B/lr_9.1_B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestAverage)
		{
			Student s1;
			s1.physics = 4;
			s1.math = 5;
			s1.speciality = COMPUTER_SCIENCE;
			s1.third.programming = 3;

			double avg = Average(s1);

			Assert::AreEqual(4.0, avg, 0.001); // (4+5+3)/3 = 4.0
		}

		TEST_METHOD(TestFindMinAverageIndex)
		{
			Student arr[3];

			arr[0].physics = 5; arr[0].math = 5; arr[0].speciality = COMPUTER_SCIENCE; arr[0].third.programming = 5;
			arr[1].physics = 3; arr[1].math = 3; arr[1].speciality = INFORMATICS; arr[1].third.numericalMethods = 3;
			arr[2].physics = 4; arr[2].math = 4; arr[2].speciality = MATH_ECONOMICS; arr[2].third.pedagogy = 4;

			int index = FindMinAverageIndex(arr, 3);

			Assert::AreEqual(1, index); // студент 2 має середній 3
		}

		TEST_METHOD(TestCountSatisfactory)
		{
			Student arr[4];

			// студент 1 - Комп'ютерні науки
			arr[0].physics = 3; arr[0].math = 4; arr[0].speciality = COMPUTER_SCIENCE; arr[0].third.programming = 3;

			// студент 2 - Інформатика
			arr[1].physics = 5; arr[1].math = 3; arr[1].speciality = INFORMATICS; arr[1].third.numericalMethods = 3;

			// студент 3 - Математика та економіка
			arr[2].physics = 4; arr[2].math = 5; arr[2].speciality = MATH_ECONOMICS; arr[2].third.pedagogy = 3;

			// студент 4 - Фізика та інформатика
			arr[3].physics = 3; arr[3].math = 3; arr[3].speciality = PHYSICS_INFORMATICS; arr[3].third.pedagogy = 4;

			int phys3, math3, prog3, num3, ped3;

			CountSatisfactory(arr, 4, phys3, math3, prog3, num3, ped3);

			Assert::AreEqual(2, phys3);   // студенти 1 і 4
			Assert::AreEqual(2, math3);   // студенти 1 і 4
			Assert::AreEqual(1, prog3);   // студент 1
			Assert::AreEqual(1, num3);    // студент 2
			Assert::AreEqual(1, ped3);    // студент 3
		}
	};
}
