#include "test.h"
#include<stdio.h>
#include <string>
#include <cassert>

void test_read_stream_open_close() {
    std::cout << "Тест open/close Read_stream: ";
    std::string str(100, 'a');
    
    Mixed_stream test_file("test_file.txt");
    test_file.open();
    test_file.write_word(str);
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
    std::cout << "Тест read_char Read_stream: ";
    
    Mixed_stream test_file("test_file.txt");
    test_file.open();
    test_file.write_text("ABC");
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
    std::cout << "Тест read_word Read_stream: ";
    
    Mixed_stream test_file("test_file.txt");
    test_file.open();
    test_file.write_text("  hello   world  ");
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
    std::cout << "Тест read_string Read_stream: ";
    
    Mixed_stream test_file("test_file.txt");
    test_file.open();
    test_file.write_text(" 1 line \n");
    test_file.write_text(" 2 line \n");
    test_file.write_text(" 3 line");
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
    std::cout << "Тест seek Read_stream: ";
    
    Mixed_stream test_file("test_file.txt");
    test_file.open();
    test_file.write_text("ABCDEFGHIJ");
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
    std::cout << "Тест get_size Read_stream: ";
    
    std::string str = "Hello World!   ";
    Mixed_stream test_file("test_file.txt");
    test_file.open();
    test_file.write_text(str);
    test_file.close();
    
    Read_stream stream("test_file.txt");
    stream.open();
    assert(stream.get_size() == str.length());
    stream.close();
    remove("test_file.txt");
    std::cout << "пройден\n";
}

void test_read_stream_is_end_of_stream() {
    std::cout << "Тест is_end_of_stream Read_stream: ";
    
    Mixed_stream test_file("test_file.txt");
    test_file.open();
    test_file.write_word("ABC");
    test_file.close();
    
    Read_stream stream("test_file.txt");
    stream.open();
    
    assert(!stream.is_end_of_stream());
    stream.read_char(); 
    assert(!stream.is_end_of_stream());
    stream.read_char(); 
    assert(!stream.is_end_of_stream());
    stream.read_char(); 
    assert(!stream.is_end_of_stream());
    stream.read_char(); // попытка чтения за концом файла
    assert(stream.is_end_of_stream());
    
    stream.close();
    remove("test_file.txt");
    std::cout << "пройден\n";
}

void test_read_stream_get_pos() {
    std::cout << "Тест get_pos Read_stream: ";
    
    Mixed_stream test_file("test_file.txt");
    test_file.open();
    test_file.write_text("ABCDE");
    test_file.close();
    
    Read_stream stream("test_file.txt");
    stream.open();
    
    assert(stream.get_pos() == 0);
    stream.read_char();
    assert(stream.get_pos() == 1);
    stream.read_char();
    assert(stream.get_pos() == 2);
    stream.seek(4);
    assert(stream.get_pos() == 4);
    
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
    
    Mixed_stream test_file("test_file.txt");
    test_file.open();
    test_file.write_char('A');
    test_file.close();
    
    Read_stream stream("test_file.txt");
    try {
        stream.read_char();//попытка чтения без открытия файла
        assert(false);
    } catch (Error e) {
        assert(e == Error::CAN_NOT_OPEN_FILE);
    }
    
    stream.open();
    stream.read_char();
    try {
        stream.read_char();//попытка чтения за концом файла
        assert(false);
    } catch (Error e) {
        assert(e == Error::END_OF_STREAM);
    }
    
    try {
        stream.seek(10);//попытка перехода на несуществующую позицию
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
    
    Mixed_stream empty_file("empty_file.txt");
    empty_file.open();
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
    
    Mixed_stream test_file("test_file.txt");
    test_file.open();
    test_file.write_word(str);
    test_file.close();
    
    Read_stream stream("test_file.txt");
    stream.open();
    
    std::string read_content;
    while(!stream.is_end_of_stream()){
        read_content += stream.read_char();
    }
    assert(read_content == str + " ");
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
    std::cout << "Тест open/close Write_stream: ";
    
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
    std::cout << "Тест write_char Write_stream: ";
    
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

void test_write_stream_write_text() {
    std::cout << "Тест write_text Write_stream: ";
    
    Write_stream stream("test_output.txt");
    stream.open();
    
    stream.write_text("First line\n");
    stream.write_text("Second line\n");
    stream.write_text("Third line");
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
    std::cout << "Тест seek Write_stream: ";
    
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
    std::cout << "Тест get_size Write_stream: ";
    
    Write_stream stream("test_output.txt");
    stream.open();
    
    assert(stream.get_size() == 0);
    
    std::string str(200, 'a');
    stream.write_text(str);
    std::cout << stream.get_size();

    assert(stream.get_size() == 200);
    stream.close();

    remove("test_output.txt");
    std::cout << "пройден\n";
}

void test_write_stream_get_pos() {
    std::cout << "Тест write_pos Write_stream: ";
    
    Write_stream stream("test_output.txt");
    stream.open();
    
    assert(stream.get_pos() == 0);
    
    stream.write_char('A');
    assert(stream.get_pos() == 1);
    
    stream.write_char('B');
    assert(stream.get_pos() == 2);
    
    stream.seek(5);
    assert(stream.get_pos() == 5);
    
    stream.close();
    remove("test_output.txt");
    std::cout << "пройден\n";
}

void test_write_stream_errors() {
    std::cout << "Тест обработки ошибок Write_stream: ";
    
    Write_stream stream_bad_path("/invalid/path/test.txt");
    try {
        stream_bad_path.open();
        assert(false);
    } catch (Error e) {
        assert(e == Error::CAN_NOT_OPEN_FILE);
    }
    
    Write_stream stream_empty("");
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
        stream.seek(-1);//попытка перехода на отрицательную позицию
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
    stream.write_text(str_expected);
    stream.close();
    
    Read_stream check_stream("test_output.txt");
    check_stream.open();
    
    std::string str;
    while (!check_stream.is_end_of_stream()) {
        str += check_stream.read_char();
    }
    
    assert(str_expected == str);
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
    stream1.write_text("123456789");
    stream1.close();
    
    Write_stream stream2("test_output.txt");
    stream2.open();
    stream2.write_text("AaBb");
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
    std::cout << "Тест open/close Mixed_stream: ";
    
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
    std::cout << "Тест чтения string Mixed_stream: ";
    
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    stream.write_text("Hello\n");
    stream.write_text("World");
    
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
    std::cout << "Тест seek Mixed_stream: ";
    
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    stream.write_text("ABCDEFGHIJ");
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
    std::cout << "Тест get_size Mixed_stream: ";
    
    std::string str = "Hello World!";
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    stream.write_text(str);
    std::cout << stream.get_size() << "\n";
    std::cout << str.length() << "\n";
    assert(stream.get_size() == str.length());
    
    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_is_end_of_stream() {
    std::cout << "Тест is_end_of_stream Mixed_stream: ";
    
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    stream.write_word("ABC");
    
    stream.seek(0);
    assert(!stream.is_end_of_stream());
    std::cout << stream.read_char();
    assert(!stream.is_end_of_stream());
    std::cout << stream.read_char();
    assert(!stream.is_end_of_stream());
    std::cout << stream.read_char(); 
    assert(!stream.is_end_of_stream());
    std::cout << stream.read_char(); //попытка чтения за концом файла
    assert(stream.is_end_of_stream());
    
    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_get_pos() {
    std::cout << "Тест get_pos Mixed_stream: ";
    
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
        stream.read_char();//попытка чтения за концом файла
        assert(false);
    } catch (Error e) {
        assert(e == Error::END_OF_STREAM);
    }
    
    try {
        stream.seek(10);//попытка перехода на позицию за пределами файла
    } catch (Error e) {
        assert(e == Error::CAN_NOT_SEEK);
    }
    
    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_empty_file() {
    std::cout << "Тест пустого файла Mixed_stream: ";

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
    for (int i = 0; i < 550; i++) {
        str += std::to_string(i);
    }
    
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    stream.write_text(str);
    
    stream.seek(0);
    std::string read_content;
    while(!stream.is_end_of_stream()){
        read_content += stream.read_char();
    }
    assert(read_content == str);
    assert(stream.is_end_of_stream());

    stream.seek(0);
    assert(stream.read_char() == '0');
    
    stream.seek(7); 
    std::cout << stream.read_char() <<"\n";
    assert(stream.read_char() == '8');

    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

void test_mixed_stream_mode_switching() {
    std::cout << "Тест переключения режимов Mixed_stream: ";
    
    Mixed_stream stream("test_mixed.txt");
    stream.open();
    
    stream.write_word("Hello");
    assert(stream.get_mode() == true); 
    
    stream.seek(0);
    assert(stream.get_mode() == false);
    assert(stream.read_word() == "Hello");
    
    stream.write_word("World");
    assert(stream.get_mode() == true);
    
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
    
    stream.seek(0);
    std::string str = stream.read_word();
    std::cout << str << "\n";
    assert(str == "A23456789");
    
    stream.close();
    remove("test_mixed.txt");
    std::cout << "пройден\n";
}

int main() {
    std::cout << "ТЕСТЫ READ_STREAM\n";
    test_read_stream_open_close();
    test_read_stream_read_char();
    test_read_stream_read_word();
    test_read_stream_read_string();
    test_read_stream_seek();
    test_read_stream_get_size();
    test_read_stream_is_end_of_stream();
    test_read_stream_get_pos();
    test_read_stream_errors();
    test_read_stream_empty_file();
    test_read_stream_buffer_operations();
    std::cout << "\n";

    std::cout << "ТЕСТЫ WRITE_STREAM\n";
    test_write_stream_open_close();
    test_write_stream_write_char();
    test_write_stream_write_text();
    test_write_stream_seek();
    test_write_stream_get_size();
    test_write_stream_get_pos();
    test_write_stream_errors();
    test_write_stream_buffer_operations();
    test_write_stream_overwrite();
    std::cout << "\n";

    std::cout << "ТЕСТЫ MIXED_STREAM\n";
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

    std::cout << "\nВсе тесты успешны\n";

    return 0;
}