#include "pch.h"
#include "CppUnitTest.h"
#include "../lab10_3/lab10_3.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(SearchTests)
	{
	public:
        TEST_METHOD(TestSearchByPhone)
        {
            char testFile[] = "t.txt";
            ofstream fout(testFile);
            fout << "10 101 2 Petrenko Prots" << endl;
            fout.close();

            string room, people;

            bool found = SearchByPhone(testFile, "10", room, people);

            Assert::AreEqual(string("101"), room);
            Assert::AreEqual(string("Petrenko, Prots"), people);

            remove(testFile);
        }

        TEST_METHOD(TestSearchBySurname)
        {
            char testFile[] = "t.txt";
            ofstream fout(testFile);
            fout << "45 312 1 Moroz" << endl;
            fout.close();

            string phone, room;

            bool found = SearchBySurname(testFile, "Moroz", phone, room);

            Assert::IsTrue(found);
            Assert::AreEqual(string("45"), phone);
            Assert::AreEqual(string("312"), room);

            remove(testFile);
        }
	};
}