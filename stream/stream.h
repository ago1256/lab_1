#pragma once
#include <iostream>
#include <string>
#include <cstdio>
#include "../errors/errors.h"

class Stream {
protected:
    std::string file_name;
    FILE* file;
    bool open_flag;
    int stream_pos;
    bool is_write_mode;

    static const int BUFFER_SIZE = 500;
    char buffer[BUFFER_SIZE];
    int buffer_pos;
    int buffer_size;
    
public:
    Stream(const std::string& f_name = "");
    virtual ~Stream() = default;
    
    virtual void open() = 0;
    virtual void close() = 0;
    virtual int seek(int ind) = 0;

    bool is_open() const;
    long get_size() const;
    long get_pos() const;
    std::string get_file_name();

    void print_file();
};

Stream::Stream(const std::string& f_name) 
    : file_name(f_name), file(nullptr), open_flag(false),
      stream_pos(0), is_write_mode(false),
      buffer_pos(0), buffer_size(0) {
}

bool Stream::is_open() const {
    return open_flag;
}

long Stream::get_size() const {
    if (!open_flag || !file) return 0;
    
    long current_pos = ftell(file);
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, current_pos, SEEK_SET);
    return size;
}

long Stream::get_pos() const {
    return stream_pos;
}

void Stream::print_file() {
    if (!open_flag || !file) {
        std::cout << "Файл закрыт\n";
        return;
    }
    
    long curr_pos = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    std::cout << "Размер файла: " << get_size() << " байт\n\n";
    std::cout << "Текущая позиция: " << get_pos() << "\n";
    
    long file_size = get_size();
    
    if (file_size > 0) {
        char* read_buffer = new char[file_size]; 
  
        size_t bytes_read = fread(read_buffer, 1, file_size, file);
  
        std::cout.write(read_buffer, bytes_read);
        
        delete[] read_buffer;
        
        std::cout << "\nПрочитано " << bytes_read << " байт\n";
    } else {
        std::cout << "Файл пуст\n";
    }
 
    fseek(file, curr_pos, SEEK_SET);
}

std::string Stream::get_file_name(){
    return file_name;
}