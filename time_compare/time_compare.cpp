#include <iostream>
#include <chrono>
#include <vector>   
#include <iostream>
#include "time_compare.h"

using clk = std::chrono::high_resolution_clock;
using ms = std::chrono::duration<double, std::milli>;

void compare_read_time_buffer() {
    
    Read_stream stream("data/long_str_for_time_compare.txt");
    stream.open();
    
    // Тест read_text
    stream.seek(0);
    auto start_text = clk::now();
    std::string text = stream.read_text();
    auto end_text = clk::now();
    std::cout << text.length() << " символов" << "\n";
    
    // Тест read_string
    stream.seek(0);
    auto start_line = clk::now();
    int line_count = 0;
    while(!stream.is_end_of_stream()) {
        std::string line = stream.read_string();
    }
    auto end_line = clk::now();

    // Тест read_word
    stream.seek(0);
    auto start_word = clk::now();
    while(!stream.is_end_of_stream()) {
        std::string line = stream.read_word();
    }
    auto end_word = clk::now();

    
    // Тест read_char
    stream.seek(0);
    auto start_char = clk::now();
    while(!stream.is_end_of_stream()) {
        stream.read_char();
    }
    auto end_char = clk::now();

    // Тест чтения из файла без буфера
    auto start_direct = clk::now();
    FILE* file = fopen("data/long_str_for_time_compare.txt", "r");
    int dir_count = 0;
    if (file) {
        setvbuf(file, NULL, _IONBF, 0);  
        int ch;
        while ((ch = fgetc(file)) != EOF) {
            dir_count++;
        }
        fclose(file);
    }
    auto end_direct = clk::now();

    
    std::cout << "\nREAD_STREAM" << std::endl;
    std::cout << "read_char: " << ms(end_char - start_char).count() << " ms" << std::endl;
    std::cout << "read_text: " << ms(end_text - start_text).count() << " ms" << std::endl;
    std::cout << "read_word: " << ms(end_word - start_word).count() << " ms" << std::endl;
    std::cout << "read_string: " << ms(end_line - start_line).count() << " ms" << std::endl;
    std::cout << "Прямое чтение из файла без буфера: " << ms(end_direct - start_direct).count() << " ms" << std::endl;
    
    stream.close();
}

void compare_write_time_buffer(){

    Read_stream stream_text("data/long_str_for_time_compare.txt");
    stream_text.open();
    stream_text.seek(0);
    std::string text = stream_text.read_text();
    stream_text.close();

    // Тест write_char
    Write_stream stream("long_file_write_time_compare.txt");
    stream.open();
    auto start_char = clk::now();
    for(int i = 0; i < text.length(); i++){
        stream.write_char(text[i]);
    }
    auto end_char = clk::now();
    

    // Тест write_text 
    stream.seek(0);
    
    std::vector<std::string> lines;
    std::string current_line;
    for(char c : text) {
        if(c == '\n') {
            lines.push_back(current_line);
            current_line.clear();
        } else {
            current_line += c;
        }
    }
    if(!current_line.empty()) {
        lines.push_back(current_line);
    }
    
    auto start_line = clk::now();
    for(const auto& line : lines) {
        stream.write_text(line);
    }
    auto end_line = clk::now();

    remove("long_file_write_time_compare.txt");
    stream.close();
    
    // Тест записи в файл с прямым доступом без буфера
    auto start_direct = clk::now();
    FILE* file1 = fopen("write_char_direct.txt", "w");
    if(file1) {
        setvbuf(file1, NULL, _IONBF, 0); 
        for(size_t i = 0; i < text.length(); i++) {
            fputc(text[i], file1);
        }
        fclose(file1);
    }
    auto end_direct = clk::now();

    std::cout << "\nWRITE_STREAM" << std::endl;
    std::cout << "write_char: " << ms(end_char - start_char).count() << " ms" << std::endl;
    std::cout << "write_text: " << ms(end_line - start_line).count() << " ms" << std::endl;
    std::cout << "Прямая запись в файл без буфера: " << ms(end_direct - start_direct).count() << " ms" << std::endl;

    stream.close();
    remove("long_file_write_time_compare.txt");
    remove("write_char_direct.txt");
}

void compare_mixed_stream_time_read() {
    
    Mixed_stream stream("data/long_str_for_time_compare.txt");
    stream.open();
    
    // Тест read_string
    stream.seek(0);
    auto start_line = clk::now();
    int line_count = 0;
    while(!stream.is_end_of_stream()) {
        std::string line = stream.read_string();
    }
    auto end_line = clk::now();

    // Тест read_word
    stream.seek(0);
    auto start_word = clk::now();
    while(!stream.is_end_of_stream()) {
        std::string line = stream.read_word();
    }
    auto end_word = clk::now();

    
    // Тест read_char
    stream.seek(0);
    auto start_char = clk::now();
    while(!stream.is_end_of_stream()) {
        stream.read_char();
    }
    auto end_char = clk::now();

    // Тест чтения из файла с прямым доступом (для сравнения)
    auto start_direct = clk::now();
    FILE* file = fopen("data/long_str_for_time_compare.txt", "r");
    int dir_count = 0;
    if (file) {
        setvbuf(file, NULL, _IONBF, 0);  
        int ch;
        while ((ch = fgetc(file)) != EOF) {
            dir_count++;
        }
        fclose(file);
    }
    auto end_direct = clk::now();

    
    std::cout << "\nMIXED_STREAM READ" << std::endl;
    std::cout << "read_char: " << ms(end_char - start_char).count() << " ms" << std::endl;
    std::cout << "read_word: " << ms(end_word - start_word).count() << " ms" << std::endl;
    std::cout << "read_string: " << ms(end_line - start_line).count() << " ms" << std::endl;
    std::cout << "Прямое чтение без буфера: " << ms(end_direct - start_direct).count() << " ms" << std::endl;
    
    stream.close();
}

void compare_mixed_stream_time_write(){

    Read_stream stream_text("data/long_str_for_time_compare.txt");
    stream_text.open();
    stream_text.seek(0);
    std::string text = stream_text.read_text();
    stream_text.close();

    // Тест write_char
    Mixed_stream stream("long_file_write_time_compare.txt");
    stream.open();
    auto start_char = clk::now();
    for(int i = 0; i < text.length(); i++){
        stream.write_char(text[i]);
    }
    auto end_char = clk::now();

    // Тест write_text 
    stream.seek(0);
    
    std::vector<std::string> lines;
    std::string current_line;
    for(char c : text) {
        if(c == '\n') {
            lines.push_back(current_line);
            current_line.clear();
        } else {
            current_line += c;
        }
    }
    if(!current_line.empty()) {
        lines.push_back(current_line);
    }
    
    auto start_line = clk::now();
    for(const auto& line : lines) {
        stream.write_text(line);
    }
    auto end_line = clk::now();

    remove("long_file_write_time_compare.txt");
    stream.close();
    
    // Тест записи напрямую  из файла без буфреа
    auto start_direct = clk::now();
    FILE* file1 = fopen("write_char_direct.txt", "w");
    if(file1) {
        setvbuf(file1, NULL, _IONBF, 0); 
        for(size_t i = 0; i < text.length(); i++) {
            fputc(text[i], file1);
        }
        fclose(file1);
    }
    auto end_direct = clk::now();

    std::cout << "\nMIXED_STREAM WRITE" << std::endl;
    std::cout << "write_char: " << ms(end_char - start_char).count() << " ms" << std::endl;
    std::cout << "write_text: " << ms(end_line - start_line).count() << " ms" << std::endl;
    std::cout << "Прямая запись в файл без буфера: " << ms(end_direct - start_direct).count() << " ms" << std::endl;

    stream.close();
    remove("long_file_write_time_compare.txt");
    remove("write_char_direct.txt");
}

int main(){
    compare_read_time_buffer();
    compare_write_time_buffer();
    compare_mixed_stream_time_read();
    compare_mixed_stream_time_write();
    return 0;
}