#include <iostream>
#include <string>
#include <memory>
#include <limits>
#include"ui.h"


std::unique_ptr<Stream> current_stream = nullptr;

void print_main_menu() {
    std::cout << "\n=== Управление потоком ===\n";
    std::cout << "1. Создать/выбрать поток\n";
    std::cout << "2. Операции с потоком\n";
    std::cout << "3. Информация о потоке\n";
    std::cout << "4. Удалить поток\n";
    std::cout << "5. Выход\n";
    std::cout << "Выберите опцию: ";
}

void create_stream() {
    std::cout << "\n=== Создание потока ===\n";
    std::cout << "1. Read_stream (только чтение)\n";
    std::cout << "2. Write_stream (только запись)\n";
    std::cout << "3. Mixed_stream (чтение и запись)\n";
    std::cout << "Выберите тип потока: ";
    
    int choice;
    std::cin >> choice;
    std::cin.ignore();
    
    std::string filename;
    std::cout << "Введите имя файла: ";
    getline(std::cin, filename);

    try {
        switch(choice) {
            case 1:
                current_stream = std::make_unique<Read_stream>(filename);
                std::cout << "Read_stream создан\n";
                break;
            case 2:
                current_stream = std::make_unique<Write_stream>(filename);
                std::cout << "Write_stream создан\n";
                break;
            case 3:
                current_stream = std::make_unique<Mixed_stream>(filename);
                std::cout << "Mixed_stream создан\n";
                break;
            default:
                std::cout << "Неверный выбор\n";
                return;
        }
        
    } catch (const std::exception& e) {
        std::cout << "Ошибка создания потока: " << e.what() << "\n";
    }
}

void print_stream_info() {
    if (!current_stream) {
        std::cout << "Поток не создан\n";
        return;
    }
    
    std::cout << "\n=== Информация о потоке ===\n";
    std::cout << "Тип: ";
    if (dynamic_cast<Read_stream*>(current_stream.get())) {
        std::cout << "Read_stream\n";
    } else if (dynamic_cast<Write_stream*>(current_stream.get())) {
        std::cout << "Write_stream\n";
    } else if (dynamic_cast<Mixed_stream*>(current_stream.get())) {
        std::cout << "Mixed_stream\n";
    }
    
    std::cout << "Состояние: " << (current_stream->is_open() ? "открыт" : "закрыт") << "\n";
    
    if (current_stream->is_open()) {
        std::cout << "Размер файла: " << current_stream->get_size() << " байт\n";
        std::cout << "Текущая позиция: " << current_stream->get_pos() << "\n";
    }
}

void delete_stream() {
    if (!current_stream) {
        std::cout << "Нет  потока для удаления\n";
        return;
    }
    
    if (current_stream->is_open()) {
        current_stream->close();
    }
    current_stream.reset();
    std::cout << "Поток удален\n";
}

void stream_operations_menu() {
    if (!current_stream) {
        std::cout << "Нет потока\n";
        return;
    }
    
    if (auto read_stream = dynamic_cast<Read_stream*>(current_stream.get())) {
        // Меню для Read_stream
        while(true) {
            std::cout << "\nRead_stream операции\n";
            std::cout << "1. Открыть файл\n";
            std::cout << "2. Закрыть файл\n";
            std::cout << "3. Прочитать символ\n";
            std::cout << "4. Прочитать слово\n";
            std::cout << "5. Прочитать строку\n";
            std::cout << "6. Прочитать весь текст\n";
            std::cout << "7. Прочитать бинарные данные\n";
            std::cout << "8. Переместить позицию\n";
            std::cout << "9. Проверить конец потока\n";
            std::cout << "10. Информация о потоке\n";
            std::cout << "11. Назад в главное меню\n";
            std::cout << "Выберите операцию: ";
            
            int choice;
            std::cin >> choice;
            std::cin.ignore();
            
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
                        char c = read_stream->read_char();
                        std::cout << "Прочитан символ: '" << c << "'\n";
                        break;
                    }
                    case 4: {
                        std::string word = read_stream->read_word();
                        std::cout << "Прочитано слово: \"" << word << "\"\n";
                        break;
                    }
                    case 5: {
                        std::string line = read_stream->read_string();
                        std::cout << "Прочитана строка: \"" << line << "\"\n";
                        break;
                    }
                    case 6: {
                        std::string text = read_stream->read_text();
                        std::cout << "Прочитан текст (" << text.length() << " символов):\n";
                        if (text.length() <= 200) {
                            std::cout << text << "\n";
                        } else {
                            std::cout << text.substr(0, 200) << "...\n";
                        }
                        break;
                    }
                   /*case 7: {
                        std::string binary = read_stream->read_binary();
                        std::cout << "Прочитано бинарных данных: " << binary.length() << " байт\n";
                        break;
                    }*/ 
                    case 8: {
                        std::cout << "Введите позицию: ";
                        int pos;
                        std::cin >> pos;
                        read_stream->seek(pos);
                        std::cout << "Позиция: " << pos << "\n";
                        break;
                    }
                    case 9: {
                        bool eos = read_stream->is_end_of_stream();
                        std::cout << "Конец потока: " << (eos ? "Да" : "Нет") << "\n";
                        break;
                    }
                    case 10:
                        print_stream_info();
                        break;
                    case 11:
                        return;
                    default:
                        std::cout << "Неверный выбор\n";
                }
            } catch (const Error& e) {
                std::cout << "Ошибка: " << static_cast<int>(e) << "\n";
            }
        }
        
    } else if (auto write_stream = dynamic_cast<Write_stream*>(current_stream.get())) {
        // Меню для Write_stream
        while(true) {
            std::cout << "\n=== Write_stream операции ===\n";
            std::cout << "1. Открыть файл\n";
            std::cout << "2. Закрыть файл\n";
            std::cout << "3. Записать символ\n";
            std::cout << "4. Записать слово\n";
            std::cout << "5. Записать текст\n";
            std::cout << "6. Переместить позицию\n";
            std::cout << "7. Информация о потоке\n";
            std::cout << "8. Назад в главное меню\n";
            std::cout << "Выберите операцию: ";
            
            int choice;
            std::cin >> choice;
            std::cin.ignore();
            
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
                        std::cout << "Введите символ: ";
                        char c;
                        std::cin >> c;
                        write_stream->write_char(c);
                        std::cout << "Символ записан\n";
                        break;
                    }
                    case 4: {
                        std::cout << "Введите слово: ";
                        std::string word;
                        std::cin >> word;
                        write_stream->write_word(word);
                        std::cout << "Слово записано\n";
                        break;
                    }
                    case 5: {
                        std::cout << "Введите текст: ";
                        std::string text;
                        std::cin.ignore();
                        getline(std::cin, text);
                        write_stream->write_text(text);
                        std::cout << "Текст записан\n";
                        break;
                    }
                    case 6: {
                        std::cout << "Введите позицию: ";
                        int pos;
                        std::cin >> pos;
                        write_stream->seek(pos);
                        std::cout << "Позиция установлена на: " << pos << "\n";
                        break;
                    }
                    case 7:
                        print_stream_info();
                        break;
                    case 8:
                        return;
                    default:
                        std::cout << "Неверный выбор\n";
                }
            } catch (const Error& e) {
                std::cout << "Ошибка: " << static_cast<int>(e) << "\n";
            }
        }
        
    } else if (auto mixed_stream = dynamic_cast<Mixed_stream*>(current_stream.get())) {
        // Меню для Mixed_stream
        while(true) {
            std::cout << "\n=== Mixed_stream операции ===\n";
            std::cout << "1. Открыть файл\n";
            std::cout << "2. Закрыть файл\n";
            std::cout << "3. Записать символ\n";
            std::cout << "4. Записать слово\n";
            std::cout << "5. Записать текст\n";
            std::cout << "6. Прочитать символ\n";
            std::cout << "7. Прочитать слово\n";
            std::cout << "8. Прочитать строку\n";
            std::cout << "9. Переместить позицию\n";
            std::cout << "10. Проверить конец потока\n";
            std::cout << "11. Проверить режим\n";
            std::cout << "12. Информация о потоке\n";
            std::cout << "13. Назад в главное меню\n";
            std::cout << "Выберите операцию: ";
            
            int choice;
            std::cin >> choice;
            std::cin.ignore();
            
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
                        std::cout << "Введите символ: ";
                        char c;
                        std::cin >> c;
                        mixed_stream->write_char(c);
                        std::cout << "Символ записан\n";
                        break;
                    }
                    case 4: {
                        std::cout << "Введите слово: ";
                        std::string word;
                        std::cin >> word;
                        mixed_stream->write_word(word);
                        std::cout << "Слово записано\n";
                        break;
                    }
                    case 5: {
                        std::cout << "Введите текст: ";
                        std::string text;
                        std::cin.ignore();
                        getline(std::cin, text);
                        mixed_stream->write_text(text);
                        std::cout << "Текст записан\n";
                        break;
                    }
                    case 6: {
                        char c = mixed_stream->read_char();
                        std::cout << "Прочитан символ: '" << c << "'\n";
                        break;
                    }
                    case 7: {
                        std::string word = mixed_stream->read_word();
                        std::cout << "Прочитано слово: \"" << word << "\"\n";
                        break;
                    }
                    case 8: {
                        std::string line = mixed_stream->read_string();
                        std::cout << "Прочитана строка: \"" << line << "\"\n";
                        break;
                    }
                    case 9: {
                        std::cout << "Введите позицию: ";
                        int pos;
                        std::cin >> pos;
                        mixed_stream->seek(pos);
                        std::cout << "Позиция установлена на: " << pos << "\n";
                        break;
                    }
                    case 10: {
                        bool eos = mixed_stream->is_end_of_stream();
                        std::cout << "Конец потока: " << (eos ? "Да" : "Нет") << "\n";
                        break;
                    }
                    case 11: {
                        bool mode = mixed_stream->get_mode();
                        std::cout << "Режим: " << (mode ? "Запись" : "Чтение") << "\n";
                        break;
                    }
                    case 12:
                        print_stream_info();
                        break;
                    case 13:
                        return;
                    default:
                        std::cout << "Неверный выбор\n";
                }
            } catch (const Error& e) {
                std::cout << "Ошибка: " << static_cast<int>(e) << "\n";
            }
        }
    }
}

int main() {
    std::cout << "=== Управление файловым потоком ===\n";
    
    while(true) {
        print_main_menu();
        
        int choice;
        std::cin >> choice;
        
        switch(choice) {
            case 1:
                create_stream();
                break;
            case 2:
                stream_operations_menu();
                break;
            case 3:
                print_stream_info();
                break;
            case 4:
                delete_stream();
                break;
            case 5:
                std::cout << "Выход...\n";
                // Автоматически закрываем поток при выходе
                if (current_stream && current_stream->is_open()) {
                    current_stream->close();
                }
                return 0;
            default:
                std::cout << "Неверный выбор. Попробуйте снова.\n";
        }
        
        // Очищаем буфер ввода
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    return 0;
}