#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <bitset>
#include <iomanip>
#include "stream/read_stream.h"
#include "stream/write_stream.h"

std::map<std::string, int> init_dict_compress() {
    std::map<std::string, int> dict;
    for (int i = 0; i < 256; ++i) {
        dict[std::string(1, static_cast<char>(i))] = i;
    }
    return dict;
}

std::map<int, std::string> init_dict_decompress() {
    std::map<int, std::string> dict;
    for (int i = 0; i < 256; ++i) {
        dict[i] = std::string(1, static_cast<char>(i));
    }
    return dict;
}

void compress_text(const std::string& file_name) {
    Read_stream stream(file_name);
    stream.open();
    std::string text = stream.read_text();
    long original_size = stream.get_size();
    stream.close();

    auto dict = init_dict_compress();
    int value = 256;
    int bit_length = 9;
    const int MAX_BIT_LENGTH = 15; 

    Write_stream compressed_stream("data/compressed.lzw");
    compressed_stream.open();

    compressed_stream.write_text(std::to_string(original_size));
    compressed_stream.write_char('\n');

    std::string bit_string = "";
    std::string curr = "";

    for (char c : text) {
        std::string next = curr + c;
        if (dict.find(next) != dict.end()) {
            curr = next;
        } else {
            int code = dict[curr];
            std::string bits = std::bitset<16>(code).to_string();
            bits = bits.substr(16 - bit_length);
            bit_string += bits;

            if (value < (1 << MAX_BIT_LENGTH)) {
                if (value == (1 << bit_length) && bit_length < MAX_BIT_LENGTH) {
                    bit_length++;
                }
                dict[next] = value;
                value++;
            }
            curr = std::string(1, c);
        }
    }

    if (!curr.empty()) {
        int code = dict[curr];
        std::string bits = std::bitset<16>(code).to_string();
        bits = bits.substr(16 - bit_length);
        bit_string += bits;
    }

    int dop_bits = (8 - (bit_string.length() % 8)) % 8;
    bit_string.append(dop_bits, '0');
    std::string byte_string;
    for (size_t i = 0; i < bit_string.length(); i += 8) {
        std::string byte_bits = bit_string.substr(i, 8);
        char byte = static_cast<char>(std::stoi(byte_bits, nullptr, 2));
        byte_string += byte;
    }

    compressed_stream.write_text(byte_string);
    long compressed_size = compressed_stream.get_size();
    compressed_stream.close();

    double compression_ratio = (double)original_size / compressed_size;

    std::cout << "Исходный файл " << original_size << " байт\n";
    std::cout <<  "Сжатый файл " << compressed_size << " байт\n";
    std::cout << "Коэффициент сжатия: " << compression_ratio << "\n";
}


void decompress_text(const std::string& file_name) {
    Read_stream compressed_stream(file_name);
    compressed_stream.open();

    std::string size_str = compressed_stream.read_string(); 
    long expected_size = std::stol(size_str);
    std::string compressed_data = compressed_stream.read_text(); 
    compressed_stream.close();

    std::string bit_string;
    for (unsigned char c : compressed_data) {
        bit_string += std::bitset<8>(c).to_string();
    }

    std::map<int, std::string> dict = init_dict_decompress();
    int value = 256;
    int bit_length = 9;
    const int MAX_BIT_LENGTH = 15;

    std::string result;
    int pos = 0;

    std::string bits = bit_string.substr(pos, bit_length);
    pos += bit_length;
    int code = std::stoi(bits, nullptr, 2);
    std::string prev = dict[code];
    result = prev;

    while ((long)result.size() < expected_size && pos < bit_string.size()) {
        if (value == (1 << bit_length) && bit_length < MAX_BIT_LENGTH) {
            bit_length++;
        }

        if (pos + bit_length > bit_string.size()) break;

        bits = bit_string.substr(pos, bit_length);
        pos += bit_length;
        code = std::stoi(bits, nullptr, 2);

        std::string curr_str;
        if (dict.count(code) != 0) {
            curr_str = dict[code];
        } else if (code == value) {
            curr_str = prev + prev[0];
        } else {
            break;
        }
        result += curr_str;
        if ((long)result.size() < expected_size) {
            if (value < (1 << MAX_BIT_LENGTH)) {
                if (value == (1 << bit_length) && bit_length < MAX_BIT_LENGTH) {
                    bit_length++;
                }
                dict[value] = prev + curr_str[0];
                value++;
            }
        }

        prev = curr_str;
    }

    if ((long)result.size() > expected_size) {
        result.resize(expected_size);
    }

    Write_stream decompressed_stream("data/decompressed_test.txt");
    decompressed_stream.open();
    decompressed_stream.write_text(result);
    decompressed_stream.close();

}

void compare_compressed_text(const std::string& f1, const std::string& f2) {
    Read_stream file_1(f1);
    Read_stream file_2(f2);
    file_1.open();
    file_2.open();
    std::string s1 = file_1.read_text();
    std::string s2 = file_2.read_text();
    file_1.close(); 
    file_2.close();

    if (s1 == s2) {
        std::cout << "Файлы совпадают, победа)\n";
    } else {
        std::cout << "Файлы различаются(\n";
    }
}

int main() {
    try {
        compress_text("data/long_str_for_time_compare.txt");
        decompress_text("data/compressed.lzw");
        compare_compressed_text("data/long_str_for_time_compare.txt", "data/decompressed_test.txt");
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}