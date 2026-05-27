#include <charconv>
#include <iostream>
#include <string>
#include <print>
#include <system_error>
#include <cmath>

// Forward Declarations
double Add(double x, double y);
double Subtract(double x, double y);
double Multiply(double x, double y);
double Divide(double x, double y);
double SquareRoot(double num);
double Squared(double num);
double Cubed(double num);

void Run();
void displayOperations();

bool IsValidChoice(int choice);
bool IsSingleNumberOperation(int choice);
bool TryParseDouble(const std::string& text, double& value);
bool TryParseInt(const std::string& text, int& value);

const int choiceMin = 1;
const int choiceMax = 8;

int main()
{
    Run();

    return 0;
}

// Calculator Core

void Run() {

    // Initialize the input & first number
    std::string input{};
    double firstNumber{};

    // Ask the user to input a number
    std::println("Enter a number: ");
    if (!std::getline(std::cin, input))
    {
        return;
    }

    // Make sure the input was a valid number
    if (!TryParseDouble(input, firstNumber))
    {
        std::println("Not a valid input.\n");
        return;
    }

    // Keep running until the user chooses exit
    while (true)
    {
        std::cout << "\nCurrent value: " << firstNumber << ".\n";

        // Initialize the operation input & choice
        std::string operationInput = {};
        int choice = {};

        // Ask the user to choose an operation
        displayOperations();

        if (!std::getline(std::cin, operationInput))
        {
            return;
        }

        // Make sure the operation input is a valid number
        if (!TryParseInt(operationInput, choice))
        {
            std::println("Please select a valid option.\n");
            continue;
        }

        // Check if the choice is between choiceMin and choiceMax
        if (!IsValidChoice(choice))
        {
            std::println("Please select a valid option.\n");
            continue;
        }

        // User selects exit, choiceMax will always equal exit
        if (choice == choiceMax)
        {
            return;
        }

        double secondNumber{};

        // Ask for a second number if the operation needs one
        if (!IsSingleNumberOperation(choice))
        {
            std::string secondInput = {};

            std::println("Enter a second number: ");
            if (!std::getline(std::cin, secondInput))
            {
                return;
            }

            // Make sure the second number is valid
            if (!TryParseDouble(secondInput, secondNumber))
            {
                std::println("Please enter a valid number.\n");
                continue;
            }
        }

        double result{};

        // Calculate the answer based on the operation choice
        switch (choice)
        {
            case 1:
                result = Add(firstNumber, secondNumber);
                break;
            case 2:
                result = Subtract(firstNumber, secondNumber);
                break;
            case 3:
                result = Multiply(firstNumber, secondNumber);
                break;
            case 4:
                if (secondNumber == 0)
                {
                    std::println("Cannot divide by zero.\n");
                    continue;
                }

                result = Divide(firstNumber, secondNumber);
                break;
            case 5:
                if (firstNumber < 0)
                {
                    std::println("Cannot square root a negative number.\n");
                    continue;
                }

                result = SquareRoot(firstNumber);
                break;
            case 6:
                result = Squared(firstNumber);
                break;
            case 7:
                result = Cubed(firstNumber);
                break;
        }

        // Save the result so the user can keep calculating with it
        std::cout << "The answer is: " << result << ".\n";
        firstNumber = result;
    }
}

bool IsValidChoice(int choice)
{
    return choice >= choiceMin && choice <= choiceMax;
}

bool IsSingleNumberOperation(int choice)
{
    return choice == 5 || choice == 6 || choice == 7;
}

void displayOperations()
{
    std::println("Choose an operation: ");
    std::println("1. Add");
    std::println("2. Subtract");
    std::println("3. Multiply");
    std::println("4. Divide");
    std::println("5. Square root");
    std::println("6. Squared");
    std::println("7. Cubed");
    std::println("8. Exit");
}

bool TryParseDouble(const std::string& text, double& value)
{
    // Check the first character to the last character to make sure the input is valid
    auto result = std::from_chars(text.data(), text.data() + text.size(), value);

    // Return true or false if it is valid
    return result.ec == std::errc{} &&
        result.ptr == text.data() + text.size();
}

bool TryParseInt(const std::string& text, int& value)
{
    // Check the first character to the last character to make sure the input is valid
    auto result = std::from_chars(text.data(), text.data() + text.size(), value);

    // Return true or false if it is valid
    return result.ec == std::errc{} &&
        result.ptr == text.data() + text.size();
}

double Add(double x, double y) {
    return x + y;
}

double Subtract(double x, double y) {
    return x - y;
}

double Multiply(double x, double y) {
    return x * y;
}

double Divide(double x, double y) {
    return x / y;
}

double SquareRoot(double num) {
    return std::sqrt(num);
}

double Squared(double num) {
    return num * num;
}

double Cubed(double num) {
    return num * num * num;
}
