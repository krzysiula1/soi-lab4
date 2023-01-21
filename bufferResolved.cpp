#include <iostream>
#include <vector>
#include <string>
#include "monitor.h"

int const threadsCounts = 4;  //liczba w�tk�w

int const bufferSize = 9;


class Buffer : public Monitor
{
private:
	Condition full;
	Condition conA;
	Condition conB;

	std::vector<char> values;

	void print(std::string name)
	{
		std::cout << "\n ###" << name << " " << values.size() << "[";
		for (auto v : values)
			std::cout << v << ",";
		std::cout << "] ###\n";
	}

public:

	void put(char value)
	{
		enter();
		if (values.size() == bufferSize) {
			wait(full);
		}

		values.push_back(value);
		print("P");
		if (values.size() > 3)
		{
			signal(conA);
		}
		if (values.size() > 3)
		{
			signal(conB);
		}
		leave();
	}

	void getA()
	{
		enter();
		if (values.size() <= 3 || values.front() == 'B') {
			wait(conA);
		}
		values.erase(values.begin());
		print("A removed");
		signal(full);
		if (values.size() > 3) {
			signal(conB);
		}
		leave();
	}

	void getB()
	{
		enter();
		if (values.size() <= 3 || values.front() == 'A')
		{
			wait(conB);
		}
		values.erase(values.begin());
		print("B removed");
		signal(full);
		if (values.size() > 3)
		{
			signal(conA);
		}
		leave();
	}
};

Buffer buffer;

void* threadProdA(void* arg)
{
	for (int i = 0; i < 20; ++i)
	{
		buffer.put('A');
	}
	return NULL;
}

void* threadProdB(void* arg)
{
	for (int i = 0; i < 20; ++i)
	{
		buffer.put('B');
	}
	return NULL;
}

void* threadConsA(void* arg)
{
	for (int i = 0; i < 30; ++i)
	{
		buffer.getA();
	}
	return NULL;
}

void* threadConsB(void* arg)
{
	for (int i = 0; i < 30; ++i)
	{
		buffer.getB();
	}
	return NULL;
}

int main()
{
#ifdef _WIN32
	HANDLE tid[threadsCounts];
	DWORD id;

	// utworzenie w�tk�w
	tid[0] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)threadProdA, 0, 0, &id);
	tid[1] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)threadProdB, 0, 0, &id);
	tid[2] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)threadConsA, 0, 0, &id);
	tid[3] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)threadConsB, 0, 0, &id);

	// czekaj na zako�czenie w�tk�w
	for (int i = 0; i <= threadsCounts; i++)
		WaitForSingleObject(tid[i], INFINITE);
#else
	pthread_t tid[threadsCounts];

	// utworzenie w�tk�w
	pthread_create(&(tid[0]), NULL, threadProd, NULL);
	pthread_create(&(tid[1]), NULL, threadProd, NULL);
	pthread_create(&(tid[2]), NULL, threadConsA, NULL);
	pthread_create(&(tid[3]), NULL, threadConsB, NULL);

	//czekaj na zako�czenie w�tk�w
	for (int i = 0; i < threadsCounts; i++)
		pthread_join(tid[i], (void**)NULL);
#endif
	return 0;
}

