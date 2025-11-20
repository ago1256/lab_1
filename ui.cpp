#include <iostream>
#include <string>
#include <limits>
#include <cctype>
#include "stream/read_stream.h"
#include "stream/write_stream.h"
#include "stream/mixed_stream.h"
#include "ui.h"

Stream* curr_stream = nullptr;

int get_int_input(const std::string& word) {
    int value;
    while (true) {
        std::cout << word;
        std::cin >> value;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка: введите число\n";
        } else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
    }
}

char get_char_input(const std::string& word) {
    std::string input;
    while (true) {
        std::cout << word;
        std::getline(std::cin, input);
        if (input.length() == 1) {
            return input[0];
        } else {
            std::cout << "Ошибка: введите один символ\n";
        }
    }
}

std::string get_word_input(const std::string& word) {
    std::string input;
    while (true) {
        std::cout << word;
        std::cin >> input;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
        bool flag = true;
        for (char c : input) {
            if (!std::isalnum(c) && c != '.') {
                flag = false;
                break;
            }
        }
        
        if (flag) {
            return input;
        } else {
            std::cout << "Некорректный ввод\n";
        }
    }
}

void print_main_menu() {
    std::cout << "\nМеню\n";
    std::cout << "1. Создать поток\n";
    std::cout << "2. Операции с потоком\n";
    std::cout << "3. Удалить поток\n";
    std::cout << "4. Выход\n";
    
    int choice = get_int_input("Выберите действие: ");
    
    try {
        switch(choice) {
            case 1:
                create_stream();
                break;
            case 2:
                stream_operations_menu();
                break;
            case 3:
                delete_stream();
                break;
            case 4:
                if (curr_stream != nullptr) {
                    if (curr_stream->is_open()) {
                        curr_stream->close();
                    }
                    delete curr_stream;
                }
                std::cout << "Выход\n";
                exit(0);
            default:
                std::cout << "Некорректный ввод\n";
                print_main_menu();
        }
    } catch (const Error& e) {
        errors_detection(e);
        print_main_menu();
    }
}

void create_stream() {
    std::cout << "\nСоздать поток\n";
    std::cout << "1. Read_stream (только чтение)\n";
    std::cout << "2. Write_stream (только запись)\n";
    std::cout << "3. Mixed_stream (чтение и запись)\n";
    
    int choice = get_int_input("Выберите тип потока: ");
    
    if (curr_stream != nullptr) {
        delete curr_stream;
        curr_stream = nullptr;
    }
    
    std::string file_name;
    std::cout << "Введите имя файла: ";
    getline(std::cin, file_name);

    try {
        switch(choice) {
            case 1:
                curr_stream = new Read_stream(file_name);
                std::cout << "Read_stream создан\n";
                break;
            case 2:
                curr_stream = new Write_stream(file_name);
                std::cout << "Write_stream создан\n";
                break;
            case 3:
                curr_stream = new Mixed_stream(file_name);
                std::cout << "Mixed_stream создан\n";
                break;
            default:
                std::cout << "Некорректный ввод\n";
                create_stream();
                return;
        }
    } catch (const Error& e) {
        errors_detection(e);
        curr_stream = nullptr;
        throw; 
    }
}


void delete_stream() {
    try {
        if (curr_stream == nullptr) {
            std::cout << "нет потока для удаления\n";
            return;
        }
        
        if (curr_stream->is_open()) {
            curr_stream->close();
        }
        delete curr_stream;
        curr_stream = nullptr;
        std::cout << "Поток удален\n";
    } catch (const Error& e) {
        errors_detection(e);
        throw;
    }
}

void read_stream_operations() {
    Read_stream* read_stream = dynamic_cast<Read_stream*>(curr_stream);
    if (read_stream == nullptr) return;
    
    while(true) {
        std::cout << "\nREAD_STREAM\n";
        std::cout << "1. Открыть файл\n";
        std::cout << "2. Закрыть файл\n";
        std::cout << "3. Прочитать символ\n";
        std::cout << "4. Прочитать слово\n";
        std::cout << "5. Прочитать строку\n";
        std::cout << "6. Прочитать весь текст\n";
        std::cout << "7. Переместить позицию\n";
        std::cout << "8. Проверить конец потока\n";
        std::cout << "9. Информация о файле\n";
        std::cout << "10. Назад в главное меню\n";
        
        int choice = get_int_input("Выберите операцию: ");
        
        try {
            switch(choice) {
                case 1:
                    read_stream->open();
                    std::cout << "Файл открыт\n";
                    break;
                case 2:
                    read_stream->close();
                    std::cout << "Файл закрыт\n";
                    break;
                case 3: {
                    if (!read_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    char c = read_stream->read_char();
                    std::cout << "Символ: '" << c << "'\n";
                    break;
                }
                case 4: {
                    if (!read_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    std::string word = read_stream->read_word();
                    std::cout << "Слово: \"" << word << "\"\n";
                    break;
                }
                case 5: {
                    if (!read_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    std::string line = read_stream->read_string();
                    std::cout << "Строка: \"" << line << "\"\n";
                    break;
                }
                case 6: {
                    if (!read_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    std::string text = read_stream->read_text();
                    std::cout << "Текст:" << text << "\n";
                    break;
                }
                case 7: {
                    if (!read_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    int pos = get_int_input("Введите позицию: ");
                    int new_pos = read_stream->seek(pos);
                    std::cout << "Позиция установлена на: " << new_pos << "\n";
                    break;
                }
                case 8: {
                    if (!read_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    bool eos = read_stream->is_end_of_stream();
                    std::cout << "Конец потока: " << (eos ? "да" : "нет") << "\n";
                    break;
                }
                case 9:
                    if (curr_stream == nullptr) {
                        std::cout << "Поток не создан\n";
                        return;
                    }
                    std::cout << "Файл: " << curr_stream->get_file_name() << "\n\n";
                    std::cout << "\nИнформация о потоке\n";
                    std::cout << "Тип: ";
                    if (dynamic_cast<Read_stream*>(curr_stream)) {
                        std::cout << "Read_stream\n";
                    } else if (dynamic_cast<Write_stream*>(curr_stream)) {
                        std::cout << "Write_stream\n";
                    } else if (dynamic_cast<Mixed_stream*>(curr_stream)) {
                        std::cout << "Mixed_stream\n";
                        Mixed_stream* mixed = dynamic_cast<Mixed_stream*>(curr_stream);
                        std::cout << "Режим: " << (mixed->get_mode() ? "запись" : "чтение") << "\n";
                    }
                    
                    std::cout << "Состояние: " << (curr_stream->is_open() ? "открыт" : "закрыт") << "\n";
                    curr_stream->print_file();
                    break;
                case 10:
                    return;
                default:
                    std::cout << "Некорректный ввод\n";
            }
        } catch (const Error& e) {
            errors_detection(e);
        }
    }
}

void write_stream_operations() {
    Write_stream* write_stream = dynamic_cast<Write_stream*>(curr_stream);
    if (write_stream == nullptr) return;
    
    while(true) {
        std::cout << "\nWRITE_STREAM ОПЕРАЦИИ\n";
        std::cout << "1. Открыть файл\n";
        std::cout << "2. Закрыть файл\n";
        std::cout << "3. Записать символ\n";
        std::cout << "4. Записать слово\n";
        std::cout << "5. Записать текст\n";
        std::cout << "6. Переместить позицию\n";
        std::cout << "7. Информация о файле\n";
        std::cout << "8. Назад в главное меню\n";
        
        int choice = get_int_input("Выберите операцию: ");
        
        try {
            switch(choice) {
                case 1:
                    write_stream->open();
                    std::cout << "Файл открыт\n";
                    break;
                case 2:
                    write_stream->close();
                    std::cout << "Файл закрыт\n";
                    break;
                case 3: {
                    if (!write_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    char c = get_char_input("Введите символ: ");
                    write_stream->write_char(c);
                    std::cout << "Символ записан\n";
                    break;
                }
                case 4: {
                    if (!write_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    std::string word = get_word_input("Введите слово: ");
                    write_stream->write_word(word);
                    std::cout << "Слово записано\n";
                    break;
                }
                case 5: {
                    if (!write_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    std::cout << "Введите текст: ";
                    std::string text;
                    getline(std::cin, text);
                    write_stream->write_text(text);
                    std::cout << "Текст записан\n";
                    break;
                }
                case 6: {
                    if (!write_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    int pos = get_int_input("Введите позицию: ");
                    int new_pos = write_stream->seek(pos);
                    std::cout << "Позиция установлена на: " << new_pos << "\n";
                    break;
                }
                case 7:
                    if (curr_stream == nullptr) {
                        std::cout << "Поток не создан\n";
                        return;
                    }
                    std::cout << "Файл: " << curr_stream->get_file_name() << "\n\n";
                    std::cout << "\nИнформация о потоке\n";
                    std::cout << "Тип: ";
                    if (dynamic_cast<Read_stream*>(curr_stream)) {
                        std::cout << "Read_stream\n";
                    } else if (dynamic_cast<Write_stream*>(curr_stream)) {
                        std::cout << "Write_stream\n";
                    } else if (dynamic_cast<Mixed_stream*>(curr_stream)) {
                        std::cout << "Mixed_stream\n";
                        Mixed_stream* mixed = dynamic_cast<Mixed_stream*>(curr_stream);
                        std::cout << "Режим: " << (mixed->get_mode() ? "запись" : "чтение") << "\n";
                    }
                    
                    std::cout << "Состояние: " << (curr_stream->is_open() ? "открыт" : "закрыт") << "\n";
                    curr_stream->print_file();
                    break;
                case 8:
                    return;
                default:
                    std::cout << "Некорректный ввод\n";
            }
        } catch (const Error& e) {
            errors_detection(e);
        }
    }
}

void mixed_stream_operations() {
    Mixed_stream* mixed_stream = dynamic_cast<Mixed_stream*>(curr_stream);
    if (mixed_stream == nullptr) return;
    
    while(true) {
        std::cout << "\nMIXED_STREAM ОПЕРАЦИИ\n";
        std::cout << "1. Открыть файл\n";
        std::cout << "2. Закрыть файл\n";
        std::cout << "3. Записать символ\n";
        std::cout << "4. Записать слово\n";
        std::cout << "5. Записать текст\n";
        std::cout << "6. Прочитать символ\n";
        std::cout << "7. Прочитать слово\n";
        std::cout << "8. Прочитать строку\n";
        std::cout << "9. Прочитать весь текст\n";
        std::cout << "10. Переместить позицию\n";
        std::cout << "11. Проверить конец потока\n";
        std::cout << "12. Проверить режим\n";
        std::cout << "13. Информация о файле\n";
        std::cout << "14. Назад в главное меню\n";
        
        int choice = get_int_input("Выберите операцию: ");
        
        try {
            switch(choice) {
                case 1:
                    mixed_stream->open();
                    std::cout << "Файл открыт\n";
                    break;
                case 2:
                    mixed_stream->close();
                    std::cout << "Файл закрыт\n";
                    break;
                case 3: {
                    if (!mixed_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    char c = get_char_input("Введите символ: ");
                    mixed_stream->write_char(c);
                    std::cout << "Символ записан\n";
                    break;
                }
                case 4: {
                    if (!mixed_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    std::string word = get_word_input("Введите слово: ");
                    mixed_stream->write_word(word);
                    std::cout << "Слово записано\n";
                    break;
                }
                case 5: {
                    if (!mixed_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    std::cout << "Введите текст: ";
                    std::string text;
                    getline(std::cin, text);
                    mixed_stream->write_text(text);
                    std::cout << "Текст записан\n";
                    break;
                }
                case 6: {
                    if (!mixed_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    char c = mixed_stream->read_char();
                    std::cout << "Символ: '" << c << "'\n";
                    break;
                }
                case 7: {
                    if (!mixed_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    std::string word = mixed_stream->read_word();
                    std::cout << "Слово: \"" << word << "\"\n";
                    break;
                }
                case 8: {
                    if (!mixed_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    std::string line = mixed_stream->read_string();
                    std::cout << "Строка: \"" << line << "\"\n";
                    break;
                }
                case 9:{
                    if (!mixed_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    std::string line = mixed_stream->read_text();
                    std::cout << "Прочитан текст: \"" << line << "\"\n";
                    break;
                }
                case 10: {
                    if (!mixed_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    int pos = get_int_input("Введите позицию: ");
                    int new_pos = mixed_stream->seek(pos);
                    std::cout << "Позиция установлена на: " << new_pos << "\n";
                    break;
                }
                case 11: {
                    if (!mixed_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    bool eos = mixed_stream->is_end_of_stream();
                    std::cout << "Конец потока: " << (eos ? "да" : "нет") << "\n";
                    break;
                }
                case 12: {
                    if (!mixed_stream->is_open()) {
                        std::cout << "Файл не открыт\n";
                        break;
                    }
                    bool mode = mixed_stream->get_mode();
                    std::cout << "Режим: " << (mode ? "запись" : "чтение") << "\n";
                    break;
                }
                case 13:
                      if (curr_stream == nullptr) {
                        std::cout << "Поток не создан\n";
                        return;
                    }
                    std::cout << "Файл: " << curr_stream->get_file_name() << "\n\n";
                    std::cout << "\nИнформация о потоке\n";
                    std::cout << "Тип: ";
                    if (dynamic_cast<Read_stream*>(curr_stream)) {
                        std::cout << "Read_stream\n";
                    } else if (dynamic_cast<Write_stream*>(curr_stream)) {
                        std::cout << "Write_stream\n";
                    } else if (dynamic_cast<Mixed_stream*>(curr_stream)) {
                        std::cout << "Mixed_stream\n";
                        Mixed_stream* mixed = dynamic_cast<Mixed_stream*>(curr_stream);
                        std::cout << "Режим: " << (mixed->get_mode() ? "запись" : "чтение") << "\n";
                    }
                    
                    std::cout << "Состояние: " << (curr_stream->is_open() ? "открыт" : "закрыт") << "\n";
                    curr_stream->print_file();
                    break;
                case 14:
                    return;
                default:
                    std::cout << "Некорректный ввод.\n";
            }
        } catch (const Error& e) {
            errors_detection(e);
        }
    }
}

void stream_operations_menu() {
    try {
        if (curr_stream == nullptr) {
            std::cout << "Поток не создан\n";
            return;
        }
        
        if (dynamic_cast<Read_stream*>(curr_stream)) {
            read_stream_operations();
        } else if (dynamic_cast<Write_stream*>(curr_stream)) {
            write_stream_operations();
        } else if (dynamic_cast<Mixed_stream*>(curr_stream)) {
            mixed_stream_operations();
        }
    } catch (const Error& e) {
        errors_detection(e);
        throw;
    }
}
void run(){
    while(true) {
        print_main_menu();
    }
}