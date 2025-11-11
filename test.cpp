#include"test.h"
#include<stdio.h>
#include <fstream>  
#include <string>
#include <cassert>



void test() {
    std::ofstream test_file("test_file.txt");
    test_file << "hello   world  ";
    test_file.close();
    
    Write_stream stream("test_file.txt");
    stream.open();
    stream.write_word("aaa");
    stream.seek(2);
    stream.write_char('B');
    stream.close();

    Read_stream stream_check("test_file.txt");
    stream_check.open();
    std::cout << stream_check.read_word();
   // assert(stream.read_char() == "hello");
    //assert(stream.read_word() == "world");
}
//Read_stream тесты
void test_read_stream_open_close() {
    std::cout << "Тест функций open/close Read_stream: ";
    std::string str(100, 'a');
    
    std::ofstream test_file("test_file.txt");
    test_file << str;
    test_file.close();
    
    Read_stream stream("test_file.txt");
    assert(!stream.is_open());
    
    stream.open();
    assert(stream.is_open());
    
    stream.close();
    assert(!stream.is_open());
    remove("test_file.txt");
    
    std::cout << "пройден\n";
}

void test_read_stream_read_char() {
    std::cout << "Тест функции read_char Read_stream: ";
    
    std::ofstream test_file("test_file.txt");
    test_file << "ABC";
    test_file.close();
    
    Read_stream stream("test_file.txt");
    stream.open();
    assert(stream.read_char() == 'A');
    assert(stream.read_char() == 'B');
    assert(stream.read_char() == 'C');


    stream.close();
    remove("test_file.txt");
    std::cout << "пройден\n";
}

void test_read_stream_read_word() {
    std::cout << "Тест функции read_word Read_stream: ";
    
    std::ofstream test_file("test_file.txt");
    test_file << "  hello   world  ";
    test_file.close();
    
    Read_stream stream("test_file.txt");
    stream.open();
    
    assert(stream.read_word() == "hello");
    assert(stream.read_word() == "world");

    stream.close();
    remove("test_file.txt");
    std::cout << "пройден\n";
}

void test_read_stream_read_string() {
    std::cout << "Тест функции read_string Read_stream: ";
    
    std::ofstream test_file("test_file.txt");
    test_file << " 1 line \n 2 line \n 3 line";
    test_file.close();
    
    Read_stream stream("test_file.txt");
    stream.open();
    
    assert(stream.read_string() == " 1 line ");
    assert(stream.read_string() == " 2 line ");
    assert(stream.read_string() == " 3 line");
    
    stream.close();
    remove("test_file.txt");
    std::cout << "пройден\n";
}

void test_read_stream_seek() {
    std::cout << "Тест функции seek Read_stream: ";
    
    std::ofstream test_file("test_file.txt");
    test_file << "ABCDEFGHIJ";
    test_file.close();
    
    Read_stream stream("test_file.txt");
    stream.open();
    
    assert(stream.read_char() == 'A');
    assert(stream.read_char() == 'B');
    
    stream.seek(0);
    assert(stream.read_char() == 'A');
    
    stream.seek(5);
    assert(stream.read_char() == 'F');
    
    stream.seek(2);
    assert(stream.read_char() == 'C');
    
    stream.close();
    remove("test_file.txt");
    std::cout << "пройден\n";
}

void test_read_stream_get_size() {
    std::cout << "Тест функции get_size Read_stream: ";
    
    std::string str = "Hello World!   ";
    std::ofstream test_file("test_file.txt");
    test_file << str;
    test_file.close();
    
    Read_stream stream("test_file.txt");
    stream.open();
    assert(stream.get_size() == str.length());
    stream.close();
    remove("test_file.txt");
    std::cout << "пройден\n";
}

void test_read_stream_is_end_of_stream() {
    std::cout << "Тест функции is_end_of_stream Read_stream: ";
    
    std::ofstream test_file("test_file.txt");
    test_file << "ABC ";
    test_file.close();
    
    Read_stream stream("test_file.txt");
    stream.open();
    
    assert(!stream.is_end_of_stream());
    stream.read_char(); // A
    assert(!stream.is_end_of_stream());
    stream.read_char(); // B
    assert(!stream.is_end_of_stream());
    stream.read_char(); // C
    assert(!stream.is_end_of_stream());
    stream.read_char(); // пробел
    assert(stream.is_end_of_stream());
    
    stream.close();
    remove("test_file.txt");
    std::cout << "пройден\n";
}

void test_read_stream_get_read_pos() {
    std::cout << "Тест функции get_read_pos Read_stream: ";
    
    std::ofstream test_file("test_file.txt");
    test_file << "ABCDE";
    test_file.close();
    
    Read_stream stream("test_file.txt");
    stream.open();
    
    assert(stream.get_read_pos() == 0);
    stream.read_char();
    assert(stream.get_read_pos() == 1);
    stream.read_char();
    assert(stream.get_read_pos() == 2);
    stream.seek(4);
    assert(stream.get_read_pos() == 4);
    
    stream.close();
    remove("test_file.txt");
    std::cout << "пройден\n";
}

void test_read_stream_errors() {
    std::cout << "Тест обработки ошибок Read_stream: ";
    
    Read_stream stream_null("null_file.txt");
    try {
        stream_null.open();
        assert(false);
    } catch (Error e) {
        assert(e == Error::CAN_NOT_OPEN_FILE);
    }
    

    std::ofstream test_file("test_file.txt");
    test_file << "A";
    test_file.close();
    
    Read_stream stream("test_file.txt");
    try {
        stream.read_char();//попытка прочесть из закрытого файла
        assert(false);
    } catch (Error e) {
        assert(e == Error::CAN_NOT_OPEN_FILE);
    }
    
    stream.open();
    stream.read_char();
    try {
        stream.read_char();//попытка считать символ после конца файла
        assert(false);
    } catch (Error e) {
        assert(e == Error::END_OF_STREAM);
    }
    
    try {
        stream.seek(10);//попытка перемещения в несуществующую позицию
        assert(false);
    } catch (Error e) {
        assert(e == Error::CAN_NOT_SEEK);
    }
    
    stream.close();
    remove("test_file.txt");
    std::cout << "пройден\n";
}

void test_read_stream_empty_file() {
    std::cout << "Тест пустого файла: ";
    
    std::ofstream empty_file("empty_file.txt");
    empty_file.close();

    Read_stream stream_empty("empty_file.txt");
    stream_empty.open();
    assert(stream_empty.is_end_of_stream());
    assert(stream_empty.get_size() == 0);

    stream_empty.close();
    remove("empty_file.txt");
    std::cout << "пройден\n";
} 


void test_read_stream_buffer_operations() {
    std::cout << "Тест буфера Read_stream: ";
    
    std::string str;
    for (int i = 0; i < 150; i++) {
        str += std::to_string(i);
    }
    
    std::ofstream test_file("test_file.txt");
    test_file << str;
    test_file.close();
    Read_stream stream("test_file.txt");
    stream.open();
    
    std::string read_content;
    while(!stream.is_end_of_stream()){
        read_content += stream.read_char();
    }
    assert(read_content == str);
    assert(stream.is_end_of_stream());

    stream.seek(0);
    assert(stream.read_char() == '0');
    
    stream.seek(9); 
    assert(stream.read_char() == '9');
    
    stream.close();
    remove("test_file.txt");
    std::cout << "пройден\n";
}

//Write_stream тесты
void test_write_stream_open_close() {
    std::cout << "Тест функций open/close Write_stream: ";
    
    Write_stream stream("test_output.txt");
    assert(!stream.is_open());
    
    stream.open();
    assert(stream.is_open());
    
    stream.close();
    assert(!stream.is_open());
    
    remove("test_output.txt");
    std::cout << "пройден\n";
}

void test_write_stream_write_char() {
    std::cout << "Тест функции write_char Write_stream: ";
    
    Write_stream stream("test_output.txt");
    stream.open();
    
    stream.write_char('A');
    stream.write_char('B');
    stream.write_char('C');
    stream.close();
    
    Read_stream check_stream("test_output.txt");
    check_stream.open();
    assert(check_stream.read_char() == 'A');
    assert(check_stream.read_char() == 'B');
    assert(check_stream.read_char() == 'C');
    check_stream.close();
    
    remove("test_output.txt");
    std::cout << "пройден\n";
}

void test_write_stream_write_word() {
    std::cout << "Тест  функции write_word Write_stream: ";
    
    Write_stream stream("test_output.txt");
    stream.open();
    
    stream.write_word("Hello");
    stream.write_word("World");
    stream.write_word("Test");
    stream.close();
    
    Read_stream check_stream("test_output.txt");
    check_stream.open();
    assert(check_stream.read_word() == "Hello");
    assert(check_stream.read_word() == "World");
    assert(check_stream.read_word() == "Test");
    check_stream.close();

    check_stream.open();
    std::string st = check_stream.read_string();
    assert(st == "Hello World Test ");

    remove("test_output.txt");
    std::cout << "пройден\n";
}

void test_write_stream_write_string() {
    std::cout << "Тест функции write_string Write_stream: ";
    
    Write_stream stream("test_output.txt");
    stream.open();
    
    stream.write_string("First line");
    stream.write_string("Second line");
    stream.write_string("Third line");
    stream.close();
    
    Read_stream check_stream("test_output.txt");
    check_stream.open();
    assert(check_stream.read_string() == "First line");
    assert(check_stream.read_string() == "Second line");
    assert(check_stream.read_string() == "Third line");
    check_stream.close();
    
    remove("test_output.txt");
    std::cout << "пройден\n";
}

void test_write_stream_seek() {
    std::cout << "Тест функции seek Write_stream: ";
    
    Write_stream stream("test_output.txt");
    stream.open();
    
    stream.write_char('A');
    stream.write_char('B');
    stream.write_char('C');
    
    stream.seek(1);
    stream.write_char('X');
    stream.close();
    
    Read_stream check_stream("test_output.txt");
    check_stream.open();
    assert(check_stream.read_word() == "AXC");
    check_stream.close();
    
    remove("test_output.txt");
    std::cout << "пройден\n";
}

void test_write_stream_get_size() {
    std::cout << "Тест функции get_size Write_stream: ";
    
    Write_stream stream("test_output.txt");
    stream.open();
    
    assert(stream.get_size() == 0);
    
    std::string str(200, 'a');
    stream.write_word(str);

    assert(stream.get_size() == 201);//201 а не 200 тк добавляется пробел в конце
    stream.close();

    remove("test_output.txt");
    std::cout << "пройден\n";
}

void test_write_stream_get_write_pos() {
    std::cout << "Тест функции write_pos Write_stream: ";
    
    Write_stream stream("test_output.txt");
    stream.open();
    
    assert(stream.get_write_pos() == 0);
    
    stream.write_char('A');
    assert(stream.get_write_pos() == 1);
    
    stream.write_char('B');
    assert(stream.get_write_pos() == 2);
    
    stream.seek(5);
    assert(stream.get_write_pos() == 5);
    
    stream.close();
    remove("test_output.txt");
    std::cout << "пройден\n";
}

void test_write_stream_errors() {
    std::cout << "Тест обработки ошибок Write_stream: ";
    
    Write_stream stream_bad_path("/invalid/path/test.txt");//неправильный путь к файлу
    try {
        stream_bad_path.open();
        assert(false);
    } catch (Error e) {
        assert(e == Error::CAN_NOT_OPEN_FILE);
    }
    
    Write_stream stream_empty("");//пустое имя файла
    try {
        stream_empty.open();
        assert(false);
    } catch (Error e) {
        assert(e == Error::CAN_NOT_OPEN_FILE);
    }
    

    Write_stream stream("test_output.txt");
    try {
        stream.write_char('A');//попытка записи в закрытый файл
        assert(false);
    } catch (Error e) {
        assert(e == Error::CAN_NOT_OPEN_FILE);
    }
    
    stream.open();
    try {
        stream.seek(-1);//отриц позиция для перемещения
        assert(false);
    } catch (Error e) {
        assert(e == Error::CAN_NOT_SEEK);
    }
    
    stream.close();
    remove("test_output.txt");
    std::cout << "пройден\n";
}

void test_write_stream_buffer_operations() {
    std::cout << "Тест буфера Write_stream: ";
    
    Write_stream stream("test_output.txt");
    stream.open();
    
    std::string str_expected;
    for (int i = 0; i < 150; i++) {
        str_expected += std::to_string(i);
    }
    stream.write_word(str_expected);
    stream.close();
    
    Read_stream check_stream("test_output.txt");
    check_stream.open();
    
    std::string str;
    while (!check_stream.is_end_of_stream()) {
        str += check_stream.read_char();
    }
    
    assert(str_expected + " " == str);
    assert(check_stream.is_end_of_stream());
    
    check_stream.close();
    

    Write_stream stream2("test_output.txt");
    stream2.open();
    stream2.seek(5); 
    stream2.write_char('a');
    stream2.close();
    
    Read_stream check_stream2("test_output.txt");
    check_stream2.open();
    check_stream2.seek(5);
    assert(check_stream2.read_char() == 'a');
    check_stream2.close();
    
    remove("test_output.txt");
    std::cout << "пройден\n";
}

void test_write_stream_overwrite() {
    std::cout << "Тест перезаписи файла Write_stream: ";
    
    Write_stream stream1("test_output.txt");
    stream1.open();
    stream1.write_string("123456789");
    stream1.close();
    
    Write_stream stream2("test_output.txt");
    stream2.open();
    stream2.write_string("AaBb");
    stream2.close();
    
    Read_stream check_stream("test_output.txt");
    check_stream.open();
    
    std::string str = check_stream.read_string();
    assert(str == "AaBb");
    
    check_stream.close();
    
    remove("test_output.txt");
    std::cout << "пройден\n";
}

// Mixed_stream тесты
void test_mixed_stream_open_close() {
    std::cout << "Тест функций open/close Mixed_stream: ";
    
    Mixed_stream stream("test_mixed.txt");
    assert(!stream.is_open());
    
    stream.open();
    assert(stream.is_open());
    
    stream.close();
    assert(!stream.is_open());
    
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_write_read_char() {
    std::cout << "Тест записи/чтения char Mixed_stream: ";
    
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    stream.write_char('A');
    stream.write_char('B');
    stream.write_char('C');
    
    stream.seek(0);
    assert(stream.read_char() == 'A');
    assert(stream.read_char() == 'B');
    assert(stream.read_char() == 'C');
    
    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_write_read_string() {
    std::cout << "Тест записи/чтения string Mixed_stream: ";
    
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    stream.write_string("Hello");
    stream.write_string("World");
    
    stream.seek(0);
    assert(stream.read_string() == "Hello");
    assert(stream.read_string() == "World");
    
    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_write_read_word() {
    std::cout << "Тест записи/чтения word Mixed_stream: ";
    
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    stream.write_word("Hello");
    stream.write_word("World");
    
    stream.seek(0);
    assert(stream.read_string() == "Hello World ");
    
    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_seek() {
    std::cout << "Тест функции seek Mixed_stream: ";
    
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    stream.write_string("ABCDEFGHIJ");
    stream.seek(0);
    assert(stream.read_char() == 'A');
    assert(stream.read_char() == 'B');
    
    stream.seek(0);
    assert(stream.read_char() == 'A');
    
    stream.seek(5);
    assert(stream.read_char() == 'F');
    
    stream.seek(2);
    assert(stream.read_char() == 'C');
    
    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_get_size() {
    std::cout << "Тест функции get_size Mixed_stream: ";
    
    std::string str = "Hello World!";
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    stream.write_string(str);
    assert(stream.get_size() == str.length()+2);//+2 тк добавляется \n
    
    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_is_end_of_stream() {
    std::cout << "Тест функции is_end_of_stream Mixed_stream: ";
    
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    stream.write_word("ABC");
    
    stream.seek(0);
    assert(!stream.is_end_of_stream());
    std::cout << stream.read_char(); // A
    assert(!stream.is_end_of_stream());
    std::cout << stream.read_char(); // B
    assert(!stream.is_end_of_stream());
    std::cout << stream.read_char(); // C
    assert(!stream.is_end_of_stream());
    std::cout << stream.read_char(); //пробел, который добавляется после слова
    assert(stream.is_end_of_stream());
    
    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_get_pos() {
    std::cout << "Тест функции get_pos Mixed_stream: ";
    
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    assert(stream.get_pos() == 0);
    
    stream.write_char('A');
    assert(stream.get_pos() == 1);
    
    stream.write_char('B');
    assert(stream.get_pos() == 2);

    
    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_errors() {
    std::cout << "Тест обработки ошибок Mixed_stream: ";
    
    Mixed_stream stream("test_mixed.txt");
    try {
        stream.read_char();
        assert(false);
    } catch (Error e) {
        assert(e == Error::CAN_NOT_OPEN_FILE);
    }
    
    stream.open();
    stream.write_char('A');
    stream.seek(0);
    stream.read_char();
    try {
        stream.read_char();//попытка прочесть после конца файла
        assert(false);
    } catch (Error e) {
        assert(e == Error::END_OF_STREAM);
    }
    
    try {
        stream.seek(10);
    } catch (Error e) {
        assert(e == Error::CAN_NOT_SEEK);
    }
    
    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_empty_file() {
    std::cout << "Тест пустого файла Mixed_stream: ";
    
    std::ofstream empty_file("empty_mixed.txt");
    empty_file.close();

    Mixed_stream stream_empty("empty_mixed.txt");
    stream_empty.open();
    assert(stream_empty.is_end_of_stream());
    assert(stream_empty.get_size() == 0);

    stream_empty.close();
    remove("empty_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_buffer_operations() {
    std::cout << "Тест буфера Mixed_stream: ";
    
    std::string str;
    for (int i = 0; i < 150; i++) {
        str += std::to_string(i);
    }
    
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    // Записываем данные
    stream.write_string(str);
    
    // Читаем обратно
    stream.seek(0);
    std::string read_content;
    while(!stream.is_end_of_stream()){
        read_content += stream.read_char();
    }
    str += '\n';
    assert(read_content == str);
    assert(stream.is_end_of_stream());

    stream.seek(0);
    assert(stream.read_char() == '0');
    
    stream.seek(9); 
    assert(stream.read_char() == '9');
    
    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_mode_switching() {
    std::cout << "Тест переключения режимов Mixed_stream: ";
    
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    // Запись -> Чтение
    stream.write_word("Hello");
    assert(stream.get_mode() == true); // режим записи
    
    stream.seek(0);
    assert(stream.get_mode() == false); // режим чтения
    assert(stream.read_word() == "Hello");
    
    // Чтение -> Запись
    stream.write_word("World");
    assert(stream.get_mode() == true); // снова режим записи
    
    stream.seek(0);
    assert(stream.read_string() == "Hello World ");
    
    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_overwrite() {
    std::cout << "Тест перезаписи Mixed_stream: ";
    
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    stream.write_word("123456789");
    
    stream.seek(0);
    stream.write_char('A');
    
    std::cout << stream.seek(0);
    std::string str = stream.read_word();
    assert(str == "A23456789");
    
    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

int main() {
    std::cout << "=== ТЕСТЫ READ_STREAM ===\n";
    test();
    test_read_stream_open_close();
    test_read_stream_read_char();
    test_read_stream_read_word();
    test_read_stream_read_string();
    test_read_stream_seek();
    test_read_stream_get_size();
    test_read_stream_is_end_of_stream();
    test_read_stream_get_read_pos();
    test_read_stream_errors();
    test_read_stream_empty_file();
    test_read_stream_buffer_operations();
    std::cout << "=== ТЕСТЫ READ_STREAM ПРОЙДЕНЫ ===\n\n";

    std::cout << "=== ТЕСТЫ WRITE_STREAM ===\n";
    test_write_stream_open_close();
    test_write_stream_write_char();
    test_write_stream_write_word();
    test_write_stream_write_string();
    test_write_stream_seek();
    test_write_stream_get_size();
    test_write_stream_get_write_pos();
    test_write_stream_errors();
    test_write_stream_buffer_operations();
    test_write_stream_overwrite();
    std::cout << "=== ТЕСТЫ WRITE_STREAM ПРОЙДЕНЫ ===\n\n";

    
    std::cout << "=== ТЕСТЫ MIXED_STREAM ===\n";
    test_mixed_stream_open_close();
    test_mixed_stream_write_read_char();
    test_mixed_stream_write_read_string();
    test_mixed_stream_write_read_word();
    test_mixed_stream_seek();
    test_mixed_stream_get_size();
    test_mixed_stream_is_end_of_stream();
    test_mixed_stream_get_pos();
    test_mixed_stream_errors();
    test_mixed_stream_empty_file();
    test_mixed_stream_buffer_operations();
    test_mixed_stream_mode_switching();
    test_mixed_stream_overwrite();
    std::cout << "=== ТЕСТЫ MIXED_STREAM ПРОЙДЕНЫ ===\n\n";

    return 0;
}
