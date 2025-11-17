#include<iostream>
#include <string>
#include <set>
#include <map>
#include <bitset>
#include <vector>
#include <cmath>
#include "stream/read_stream.h"
#include "stream/write_stream.h"


std::map<std::string, int> init_dict() {
    std::map<std::string, int> dict;
    for(int i = 0; i < 256; i++) {
        dict[std::string(1, static_cast<char>(i))] = i;
    }
    return dict;
}

void compress_text(const std::string& file_name) {
    Read_stream stream(file_name);
    stream.open();
    std::string text = stream.read_text();
    std::cout << text;
    stream.close();

    std::map<std::string, int> dict = init_dict();
    std::vector<int> res;
    
    int length = 9;
     int value = 256;
    std::string s;
    for(int i = 0; i < text.length(); i++) {
        char symb = text[i];

        if(dict.count(s + symb)) {
            s = s + symb;
        }
        else {
            res.push_back(dict[s]);
            
            if(value >= (1 << length)) {
                length += 1;
            }
            dict[s + symb] = value;
            value += 1;
            s = std::string(1, symb);
            
            if(length > 13) {
                std::cout << "макс длина кода";
                break;            
            }
        }
    }
    
    if(!s.empty()) {
        res.push_back(dict[s]);
    }


    Write_stream compressed_stream("compressed.lzw");
    compressed_stream.open();
    
    compressed_stream.write_text(std::to_string(length) + "\n");
    compressed_stream.write_text(std::to_string(res.size()) + "\n");
    
    std::string bit_string;
    for(int code : res) {
        bit_string += std::bitset<16>(code).to_string().substr(16 - length);
    }

    std::string byte_string;
    for(int i = 0; i < bit_string.length(); i += 8) {
        std::string byte_str = bit_string.substr(i, 8);
        while(byte_str.length() < 8) byte_str += "0";
        char byte = static_cast<char>(std::stoi(byte_str, nullptr, 2));
        byte_string += byte;
    }
    
    compressed_stream.write_text(byte_string);
   
    int original_size = text.size();
    int compressed_size = compressed_stream.get_size();
    double compress_ratio = (double)original_size / compressed_size;
    compressed_stream.close();
    
    std::cout << "\n";
    std::cout << "Исходный: " << original_size << " байт" << std::endl;
    std::cout << "Сжатый: " << compressed_size << " байт" << std::endl;
    std::cout << "Коэффициент сжатия: " << compress_ratio << std::endl;
}



void decompress_text(const std::string& file_name) {
    // Прямое чтение файла, минуя Stream классы
    FILE* file = fopen(file_name.c_str(), "rb");
    if (!file) {
        std::cout << "Ошибка открытия файла" << std::endl;
        return;
    }
    
    // Определяем размер файла
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    std::cout << "Прямое чтение: размер файла=" << file_size << " байт" << std::endl;
    
    // Читаем весь файл
    std::vector<char> buffer(file_size);
    size_t bytes_read = fread(buffer.data(), 1, file_size, file);
    fclose(file);
    
    std::cout << "Прямое чтение: прочитано " << bytes_read << " байт" << std::endl;
    
    if (bytes_read != file_size) {
        std::cout << "ПРЕДУПРЕЖДЕНИЕ: прочитано не весь файл!" << std::endl;
    }
    
    std::string entire_file(buffer.data(), bytes_read);
    
    // Дальше ваш код парсинга...
    size_t pos = 0;
    
    // Читаем length
    std::string length_str;
    while (pos < entire_file.size() && entire_file[pos] != '\n') {
        length_str += entire_file[pos];
        pos++;
    }
    pos++; // Пропускаем '\n'
    
    // Читаем code_count
    std::string count_str;
    while (pos < entire_file.size() && entire_file[pos] != '\n') {
        count_str += entire_file[pos];
        pos++;
    }
    pos++; // Пропускаем '\n'
    
    int length = std::stoi(length_str);
    int code_count = std::stoi(count_str);
    
    std::cout << "Метаданные: length=" << length << ", code_count=" << code_count << std::endl;
    std::cout << "Начало данных: " << pos << std::endl;
    std::cout << "Доступно данных: " << (entire_file.size() - pos) << " байт" << std::endl;
    
    // Бинарные данные
    std::string binary_data = entire_file.substr(pos);
    
    // Преобразуем в биты
    std::string bit_string;
    for (unsigned char byte : binary_data) {
        bit_string += std::bitset<8>(byte).to_string();
    }
    
    std::cout << "Битовая строка: " << bit_string.length() << " бит" << std::endl;
    std::cout << "Ожидалось бит: " << (code_count * length) << std::endl;
    
    
    // Восстанавливаем коды из битовой строки
    std::vector<int> codes;
    for(int i = 0; i < code_count; i++) {
        std::string code_bits = bit_string.substr(i * length, length);
        codes.push_back(std::stoi(code_bits, nullptr, 2));
    }

    std::cout << "Восстановлено кодов: " << codes.size() << std::endl;
    
    std::map<int, std::string> dict;
    for(int i = 0; i < 256; i++) {
        dict[i] = std::string(1, static_cast<char>(i));
    }
    
    Write_stream decompressed_stream("decompressed_file.txt");
    decompressed_stream.open();
    int value = 256;
    
    std::string prev_word = dict[codes[0]];  
    decompressed_stream.write_text(prev_word);
    for(int i = 1; i < codes.size(); i++){
        int code = codes[i];
        if(dict.count(code)){
            decompressed_stream.write_text(dict[code]);
            dict[value] = prev_word + dict[code].substr(0, 1);
            prev_word = dict[code];
            value++;
        }
        else{
            decompressed_stream.write_text(prev_word + prev_word.substr(0, 1));
            dict[value] = prev_word + prev_word.substr(0, 1);
            prev_word = prev_word + prev_word.substr(0, 1);
            value++;
        }
    }
    decompressed_stream.close();
}


int main() {
    compress_text("long_str_for_time_compare.txt");
    decompress_text("compressed.lzw");
    return 0;
}