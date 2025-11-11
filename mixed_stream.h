#pragma once
#include <iostream>
#include <stdio.h>
#include <string>
#include <cstdio>
#include "errors.h"

class Mixed_stream {
private:
    std::string file_name;
    FILE* file;
    bool open_flag;
    
    static const int READ_BUFFER_SIZE = 500;
    static const int WRITE_BUFFER_SIZE = 500;
    char read_buffer[READ_BUFFER_SIZE];  
    char write_buffer[WRITE_BUFFER_SIZE]; 
    int read_buffer_pos;
    int read_buffer_size;
    int write_buffer_pos;
    int pos;
    
    bool is_write_mode;  //true - запись, false - чтение
    
    void fill_buffer() {
        if (!file) return;
        read_buffer_size = fread(read_buffer, sizeof(char), READ_BUFFER_SIZE, file);
        read_buffer_pos = 0;
    }
    
    void flush() {
        if (write_buffer_pos > 0 && file) {
            int symb = fwrite(write_buffer, sizeof(char), write_buffer_pos, file);
            if (symb != write_buffer_pos) {
                throw Error::CAN_NOT_WRITE;
            }
            write_buffer_pos = 0;
        }
    }

    void write_from_buffer() {
        if (write_buffer_pos > 0 && file) {
            int symb = fwrite(write_buffer, sizeof(char), write_buffer_pos, file);
            if (symb != write_buffer_pos) {
                throw Error::CAN_NOT_WRITE;
            }
            write_buffer_pos = 0;
        }
    }
    
    void switch_to_read_mode() {
        if (is_write_mode) {
            if (write_buffer_pos > 0) {
                flush();
            }
            is_write_mode = false;
            fill_buffer(); 
        }
    }
    
    void switch_to_write_mode() {
        if (!is_write_mode) {
            read_buffer_pos = read_buffer_size = 0;
            is_write_mode = true;
        }
    }

public:
    Mixed_stream();
    Mixed_stream(const std::string& file_name = "");

    void open();
    void close();

    bool is_open() const;
    bool is_end_of_stream() const;

    void write_char(const char& value);
    void write_word(const std::string& value);
    void write_string(const std::string& value);
    int get_pos() const;

    char read_char();
    std::string read_word(int count);
    std::string read_string();

    int seek(int new_pos);
    void flush();
    
    bool get_mode() const { return is_write_mode; }  
    long get_size() const;
};

inline Mixed_stream::Mixed_stream(const std::string& f_name) {
    file = nullptr;
    open_flag = false;
    file_name = f_name;
    read_buffer_pos = 0;
    read_buffer_size = 0;
    write_buffer_pos = 0;
    pos = 0;
    is_write_mode = false; 
}

inline void Mixed_stream::open() {
    if (open_flag) return;
    
    if (file_name.empty()) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    file = fopen(file_name.c_str(), "r+"); 
    if (!file) {
        file = fopen(file_name.c_str(), "w+");
        if (!file) {
            throw Error::CAN_NOT_OPEN_FILE;
        }
    }
    open_flag = true; 
    pos = 0;
    is_write_mode = false;
    fill_buffer();
}

inline void Mixed_stream::close() {
    if (is_open() && file) {
        flush();
        fclose(file);
        file = nullptr;
        open_flag = false;
        read_buffer_pos = read_buffer_size = 0;
        write_buffer_pos = 0;
        pos = 0;
        is_write_mode = false;
    }
}

inline bool Mixed_stream::is_open() const {
    return open_flag;
}
// мб просто false возвращать
inline bool Mixed_stream::is_end_of_stream() const {
    if (!open_flag || !file || is_write_mode) return false;
    
    if (read_buffer_pos < read_buffer_size) return false;
    
    return feof(file) != 0;
}

inline long Mixed_stream::get_size() const {
    if (!open_flag || !file) return 0;
    
    long current_pos = ftell(file);
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, current_pos, SEEK_SET);
    return size;
}

inline void Mixed_stream::write_char(const char& value) {
    if (!open_flag || !file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    switch_to_write_mode();
    
    int symb = fwrite(&value, sizeof(char), 1, file);
    if (symb != 1) {
        throw Error::CAN_NOT_WRITE;
    }
    pos++;
}

inline void Mixed_stream::write_word(const std::string& value) {
    if (!open_flag || !file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    switch_to_write_mode();

    for(int i = 0; i<value.length();  i++){
        if(write_buffer_pos >= WRITE_BUFFER_SIZE){
            pos += write_buffer_pos;
            write_from_buffer();
        }
        write_buffer[write_buffer_pos] = value[i];
        write_buffer_pos++;
    }

    if(write_buffer_pos >= WRITE_BUFFER_SIZE){
        pos += write_buffer_pos;
        write_from_buffer();
    }
    write_buffer[write_buffer_pos++] = ' ';
    
    flush();
}

inline void Mixed_stream::write_string(const std::string& value) {
        if (!open_flag || !file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    switch_to_write_mode();

        if (!open_flag || !file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }

    for (int i = 0; i < value.length(); i++) {
        if (write_buffer_pos >= WRITE_BUFFER_SIZE) {
            pos += write_buffer_pos;
            write_from_buffer();
        }
        write_buffer[write_buffer_pos] = value[i];
        write_buffer_pos++;
    }
    
    if (write_buffer_pos >= WRITE_BUFFER_SIZE) {
        pos += write_buffer_pos;
        write_from_buffer();
    }
    write_buffer[write_buffer_pos++] = '\n';
    
    flush();
}


inline char Mixed_stream::read_char() {
    if (!open_flag || !file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    switch_to_read_mode();
    
    if (read_buffer_pos >= read_buffer_size) {
        if (feof(file)) {
            throw Error::END_OF_STREAM;
        }
        fill_buffer();
        if (read_buffer_size == 0) {
            throw Error::END_OF_STREAM;
        }
    }
    
    char symb = read_buffer[read_buffer_pos];
    read_buffer_pos++;
    pos++;
    return symb;
}

inline std::string Mixed_stream::read_word(int count) {

    std::string word;
    try {
    char symb = read_char();
    while(std::isspace(symb)){
        symb = read_char();
     }
    while(!std::isspace(symb)){
        word += symb;
        symb = read_char();
    }
    }
    catch (const Error& e) {
        if (e != Error::END_OF_STREAM) {
            throw;
        }
    }
    return word;
}

inline std::string Mixed_stream::read_string() {
    std::string line;
    try {
        while (true) {
            char symb = read_char();
            if (symb == '\n') {
                break;
            }
            line += symb;
        }
    } catch (const Error& e) {
        if (e != Error::END_OF_STREAM) {
        throw;
        }
    }
    return line;
}



inline int Mixed_stream::seek(int ind) {
    if (!open_flag || !file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    if (is_write_mode) {
        flush();
    } else {
        read_buffer_pos = read_buffer_size = 0;
    }
    
    int res = fseek(file, ind, SEEK_SET);
    if (res != 0) {
        throw Error::CAN_NOT_SEEK;
    }
    
    pos = ind;
    is_write_mode = false;  
    fill_buffer();
    return pos;
}

inline int Mixed_stream::get_pos() const {
    return pos;
}


