#include "InputHelper.h"
#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <conio.h>
#include <Windows.h>


int InputHelper::getInt(const std::string& prompt, int minOption, int maxOption)
{
	std::string input;
	while (true)
	{
		std::cout << prompt << " (" << minOption << "-" << maxOption << "): ";
		std::getline(std::cin, input);

		try
		{
			size_t prossedChars = 0;
			int choice = std::stoi(input, &prossedChars);

			if (prossedChars != input.length())
			{
				std::cout << "[!] Invalid input. Please enter numbers only.\n";
				continue;
			}

			if (choice >= minOption && choice <= maxOption)
			{
				return choice;
			}
			std::cout << "[!} Please enter a number between " << minOption << " and " << maxOption << ".\n";
		}
		catch (const std::invalid_argument&)
		{
			std::cout << "[!] Invalid input. Please enter a valid number.\n";
		}
		catch (const std::out_of_range&)
		{
			std::cout << "[!] Number is out of range. Please try again.\n";
		}
	}
}

std::string InputHelper::getString(const std::string& prompt)
{
	std::string input;
	while (true)
	{
		std::cout << prompt;
		std::getline(std::cin, input);

		size_t firstChar = input.find_first_not_of(" \t\r\n");
		if (firstChar != std::string::npos)
		{
			return input.substr(firstChar);
		}
		std::cout << "[!] Input cannot be empty. Please try again.\n";
	}
}

void InputHelper::clearScreen()
{
	system("cls");
}

void InputHelper::pauseScreen(const std::string& message)
{
	std::cout << message;
	std::string dummy;
	std::getline(std::cin, dummy);
}

char InputHelper::getSingleKey()
{
	int ch = _getch();

	if (ch == 0 || ch == 224)
	{
		(void)_getch();
		return '\0';
	}
	return static_cast<char>(ch);
}

void InputHelper::setColor(ConsoleColor color)
{
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hConsole, static_cast<WORD>(color));
}

void InputHelper::resetColor()
{
	setColor(ConsoleColor::Default);
}