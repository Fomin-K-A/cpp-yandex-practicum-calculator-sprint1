#include <assert.h>
#include <sstream>
#include <iostream>	

#include "calculator.h"

void TestReadNumber() { 
	//Инициализирую переменные
	Number num = 0;
	bool is_ok = false;
	std::istringstream input;
	std::ostringstream err;



	//1-Тест чтения чисел
	input.str("42");

	auto* old_buf_in = std::cin.rdbuf(input.rdbuf());//Подменяем поток и сохраняем его

	is_ok = ReadNumber(num);

	std::cin.rdbuf(old_buf_in);
	input.clear();//Сбрасываем флаги

	assert(is_ok == true);
	assert(num == 42);



	//2-Тест некоректного ввода
	num = 0;

	input.str("Hello");//Замена содержимого потока

	old_buf_in = std::cin.rdbuf(input.rdbuf());
	auto* old_buf_out = std::cerr.rdbuf(err.rdbuf());

	is_ok = ReadNumber(num);

	assert(num == 0);
	assert(is_ok == false);
	assert(err.str() == "Error: Numeric operand expected\n");

	std::cin.rdbuf(old_buf_in);
	std::cerr.rdbuf(old_buf_out);

	input.clear();
	err.clear();
}

int main() {
	TestReadNumber();
	std::cout << "All tests passed !\n";
}