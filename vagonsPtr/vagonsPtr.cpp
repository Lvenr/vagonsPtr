#include <iostream>
#include <string>
#include <Windows.h>
#include <cstdlib>
#include <ctime>

//=======================================================================================================
bool randomFilling = false;
bool allEmpty = false;
const int sizeWagons = 18;
const int sizeSeats = 36;

void train();
void newTrain(int** trainArray);
void deleteTrainArray(int** trainArray);
void chooseTrain(int** trainArray);
void totalFreeSeats(int** trainArr);
void totalFreeVagonSeats(int** trainArr);
int counterFreeSeats(int** trainArr, int wagon);
int countTotalFreeSeats(int** trainArray);

bool isNubmer(const std::string& str);
inline void Err(int time = 1500);
inline void Getline(std::string& str)
{
    std::getline(std::cin, str, '\n');
}

//=======================================================================================================

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand(time(NULL));

    while (true)
    {
        system("cls");
        std::string choose;
        int chooseInt;

        std::cout << "Выберите тип заполненния\n1 - Рандомное заполнение\n2 - Всё пусто\n3 - Выход\nВвод: ";
        Getline(choose);

        if (isNubmer(choose))
        {
            chooseInt = std::stoi(choose);
            switch (chooseInt)
            {
            case 1: randomFilling = true; train(); break;
            case 2: allEmpty = true; train(); break;
            case 3: return 0;
            default: Err();
            }
        }
    }

    return 0;
}

//=======================================================================================================

void train()
{
    int** trainArr = new int* [sizeWagons];
    for (size_t i = 0; i < sizeWagons; ++i)
    {
        trainArr[i] = new int[sizeSeats];
    }

    newTrain(trainArr);
    chooseTrain(trainArr);

    deleteTrainArray(trainArr);
}

void newTrain(int** trainArray)
{
    for (size_t i = 0; i < sizeWagons; i++)
    {
        for (size_t j = 0; j < sizeSeats; j++)
        {
            if (randomFilling)
            {
                trainArray[i][j] = rand() % 2;
            }
            else
            {
                trainArray[i][j] = 0;
            }
        }
    }
    std::cout << "Поезд инициализирован. " << (randomFilling ? "Случайное заполнение." : "Все места свободны.") << std::endl;
    Sleep(2000);
}

void chooseTrain(int** trainArray)
{
    std::string choice;
    int choiceInt;

    do {
        system("cls");
        std::cout << "1 - показать свободные места в вагоне\n2 - показать общее кол-во свободных мест\n3 - Выход\nВвод: ";
        Getline(choice);

        if (isNubmer(choice))
        {
            choiceInt = std::stoi(choice);
            switch (choiceInt)
            {
            case 1:
                totalFreeVagonSeats(trainArray);
                break;
            case 2:
                totalFreeSeats(trainArray);
                break;
            case 3:
                return;
            default:
                Err();
            }
        }
        else
        {
            Err();
        }
    } while (choiceInt != 3);
}

void totalFreeSeats(int** trainArr)
{
    system("cls");
    int totalFree = countTotalFreeSeats(trainArr);
    int totalSeats = sizeWagons * sizeSeats;
    std::cout << "Общее количество свободных мест: " << totalFree;
    std::cout << "\nВсего мест в поезде: " << totalSeats;
    std::cout << "\nЗанято мест: " << (totalSeats - totalFree) << std::endl;
    Sleep(3000);
}

int counterFreeSeats(int** trainArr, int wagon)
{
    if (wagon < 1 || wagon > sizeWagons)
    {
        return -1;
    }

    int freeCount = 0;
    for (size_t j = 0; j < sizeSeats; j++)
    {
        if (trainArr[wagon - 1][j] == 0)
        {
            freeCount++;
        }
    }
    return freeCount;
}

void totalFreeVagonSeats(int** trainArr)
{
    system("cls");
    std::string wagonStr;
    int wagon;

    std::cout << "Введите номер вагона (1 - " << sizeWagons << "): ";
    Getline(wagonStr);

    if (isNubmer(wagonStr))
    {
        wagon = std::stoi(wagonStr);
        int freeSeats = counterFreeSeats(trainArr, wagon);
        if (freeSeats != -1)
        {
            std::cout << "Свободных мест в вагоне: " << wagon << ": " << freeSeats
                << " из " << sizeSeats << std::endl;
            Sleep(2000);
        }
        else
        {
            Err();
        }
    }
    else
    {
        Err();
    }

}

int countTotalFreeSeats(int** trainArray)
{
    int totalFree = 0;
    for (size_t i = 0; i < sizeWagons; i++)
    {
        for (size_t j = 0; j < sizeSeats; j++)
        {
            if (trainArray[i][j] == 0)
            {
                totalFree++;
            }
        }
    }
    return totalFree;
}

void deleteTrainArray(int** trainArray)
{
    for (size_t i = 0; i < sizeWagons; ++i) {
        delete[] trainArray[i];
    }
    delete[] trainArray;
}

bool isNubmer(const std::string& str)
{
    if (str.empty() || str.size() >= 10)
    {
        std::cout << "Ошибка длины числа. Максимум девятизначные числа\n\n";
        Sleep(1500);
        return false;
    }

    for (size_t i = 0; i < str.size(); i++)
    {
        if (!std::isdigit(str[i]))
        {
            std::cout << "Ваш ввод не является числом\n\n";
            Sleep(1500);
            return false;
        }
    }
    return true;
}

inline void Err(int time)
{
    std::cout << "\nНекорректный ввод\n\n";
    Sleep(time);
    system("cls");
}