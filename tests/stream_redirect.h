#pragma once

#include <iostream>

class StreamRedirect {
public:
	//Передаём поток и новый буфер, затем поток записываем сохраняем буфер и сразу же подменяем его
	StreamRedirect(std::ios& stream, std::streambuf* new_buf) : stream_(stream), old_buffer_(stream.rdbuf(new_buf)) {}; 
	~StreamRedirect() {
		stream_.rdbuf(old_buffer_);
	}
	StreamRedirect(const StreamRedirect&) = delete; //Запрещаем копирующий конструктор
	StreamRedirect& operator =(const StreamRedirect&) = delete; //Запрещаем присваивать копированием
private:
	std::ios& stream_;
	std::streambuf* old_buffer_;
};