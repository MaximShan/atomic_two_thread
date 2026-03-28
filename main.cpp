#include <iostream>
#include <chrono>
#include <thread>
#include "Windows.h"
#include <atomic>

std::atomic<int> val = 0;
int add(std::atomic<int>& x) {
	for (int i = 0; i < 10; i++) {
		std::this_thread::sleep_for(std::chrono::seconds(1));
		x++;
		std::cout << "Инкремент = " << x << std::endl;
	}
	return x;
}
int sub(std::atomic<int>& x) {
	for (int i = 0; i < 10; i++) {
		std::this_thread::sleep_for(std::chrono::seconds(2));
		x--;
		std::cout << "Декремент = " << x << std::endl;
	}
	return x;
}
int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	

	std::thread t1(add, std::ref(val));
	std::thread t2(sub, std::ref(val));

	t1.join();
	t2.join();

	std::cout << "Финальное значение: " << val << std::endl;

	return 0;
}