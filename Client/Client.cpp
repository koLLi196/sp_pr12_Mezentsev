// Client.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <windows.h>;

using namespace std;

#define PRINTER_MUTEX L"Mutex"


int main()
{
	setlocale(0, "RUS");
	srand(time(NULL));
	Sleep(1000);
	

	//рандомный выбор приоритета процесса
	int prioIndex = rand() % 3;
	DWORD priorities[] = { IDLE_PRIORITY_CLASS, NORMAL_PRIORITY_CLASS, HIGH_PRIORITY_CLASS };
	const char* prioNames[] = { "фон", "норм", "выс" };

	//изменение процесса
	SetPriorityClass(GetCurrentProcess(), priorities[prioIndex]);
	cout << "Приоритет: " << prioNames[prioIndex] << endl;

	//открытие (права доступа, не наследует доч. мьютиксы)
	HANDLE hMutex = OpenMutex(MUTEX_ALL_ACCESS, FALSE, PRINTER_MUTEX);

	if (hMutex == NULL) {
		cout << "ОШИБКА: Принтер не запущен..." << endl;
		return 1;
	}

	cout << "Нажмите Enter для печати: ";
	cin.ignore();

	cout << "Ожидание доступа..." << endl;

	// 
	DWORD waitPrinter = WaitForSingleObject(hMutex, INFINITE);


	cout << "Отправка на печать!!!" << endl;

	DWORD randTime = 1000 + rand() % 10001;
	Sleep(randTime);

	if (randTime > 10000) {
		cout << "ОШИБКА: слишком долгая печать" << endl;
		//return 1;
	}

	cout << "Печать завершена!" << endl;
	ReleaseMutex(hMutex);

	CloseHandle(hMutex);
	
	//return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
