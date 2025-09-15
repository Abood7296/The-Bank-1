#pragma once
#include <iostream>
#include <string>
using namespace std;

namespace MyInputLib
{
	int ReadNumber()
	{
		int Number;

		cout << "Please enter your number?\n"; 
		cin >> Number;

		return Number;
	}
	int ReadPositiveNumber(string Message)
	{
		int Number = 0;
		do
		{
			cout << Message << endl;
			cin >> Number;
		} while (Number <= 0);

		return Number;
	}
	void ReadArray(int arr[100], int& arrLength)
	{
		cout << "\nEnter Number Of Eelments:\n";
		cin >> arrLength;

		cout << "\nEnter Array Elements: \n";
		for (int i = 0; i < arrLength; i++)
		{
			cout << "Elements [" << i + 1 << "] : ";
			cin >> arr[i];
		}
		cout << endl;
	}

	string ReadString()
	{
		string S1;
		cout << "Please Enter Your String?\n";
		getline(cin, S1);
		return S1;
	}


}
