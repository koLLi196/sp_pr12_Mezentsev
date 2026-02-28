// pr12_syst.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <windows.h>

using namespace std;


#define PRINTER_MUTEX L"Mutex"

int main()
{
	setlocale(0, "RUS");
	//создание мьютикса
	srand(time(NULL));
	//(автоматическое присваивание, имя мьютекса)
	HANDLE hMutex = CreateMutex(NULL, TRUE, PRINTER_MUTEX);
	DWORD printerResult;

	if (hMutex == NULL) {
		cout << "Ошибка с мютексом" << endl;
		return 1;
	}

	cout << "Принтер готов..." << endl;

	//Текущее время тиков
	int last= GetTickCount();
	//Печатает ли принтер в данный момент
	bool print = false;

	while (true) {

		if (!print) {
			//освобождение мьютикса
			ReleaseMutex(hMutex);
			//состояние мьютикса
			printerResult = WaitForSingleObject(hMutex, 0);
			if (printerResult == WAIT_TIMEOUT) {
				cout << "\nЗадание получено. Печать..." << endl;
				print = true;
				WaitForSingleObject(hMutex, INFINITE);
				int printTime = 1000 + rand() % 10001;
				Sleep(printTime);
				cout << "Время печати: " << printTime / 1000.0 << " секунд" << endl;

				if (printTime > 10000) {
					cout << "ОШИБКА ПЕЧАТИ!" << endl;
				}
				else {
					cout << "Печать успешно завершена!" << endl;
				}

				ReleaseMutex(hMutex);
				print = false;
				last = GetTickCount();
			}
		}
		else {
			Sleep(1000);
		}

		if (GetTickCount() - last > 60000) {
			cout << "Принтер выключился" << endl;
			break;
		}
	}


	CloseHandle(hMutex);
	return 0;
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
