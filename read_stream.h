#pragma once
#include <cctype>
#include <iostream>
#include <stdio.h>
#include <string>
#include <cstdio>
#include "errors.h"

class Read_stream {
private:

    std::string file_name;
    FILE* file;
    bool open_flag;
    
    static const int BUFFER_SIZE = 1000;
    char buffer[BUFFER_SIZE]; 
    int buffer_pos;
    int buffer_size;
    int read_pos;
    
    void fill_buffer() {  
        if (!file) return;
        buffer_size = fread(buffer, sizeof(char), BUFFER_SIZE, file);
        buffer_pos = 0; 
    }

public:
    Read_stream(const std::string& f_name = "");
    void open();
    void close();
    bool is_open() const;
    bool is_end_of_stream() const;
    long get_size() const;
    long get_read_pos() const;
    int seek(int ind);
    char read_char();
    std::string read_word();
    std::string read_string();
    std::string read_text();
    void flush();
    ~Read_stream();
};

inline Read_stream::Read_stream(const std::string& f_name) {
    file = nullptr;
    open_flag = false;
    file_name = f_name;
    buffer_pos = 0;
    buffer_size = 0;
    read_pos = 0;
}


inline Read_stream::~Read_stream() {
    close();
}

inline bool Read_stream::is_open() const{
    return open_flag;
}

inline void Read_stream::open() {
    if (open_flag) return;
    
    if (file_name.empty()) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    file = fopen(file_name.c_str(), "r");
    if (!file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    open_flag = true; 
    fill_buffer();
}

inline void Read_stream::close() {
     if (is_open() && file) {
        fclose(file);
        file = nullptr;
        open_flag = false;
        buffer_pos = 0;
        buffer_size = 0;
        read_pos = 0;
    }

}

inline bool Read_stream::is_end_of_stream() const {
    if (!open_flag || !file) {
        return true;
    }
    
    if (buffer_pos < buffer_size) {
        return false;
    }
    int ch = fgetc(file);
    if (ch == EOF) {
        return true;
    } else {
        ungetc(ch, file);
        return false;
    }
}


inline long Read_stream::get_size() const {
    if (!open_flag || !file) {
        return 0;
    }
    
    long curr_pos = ftell(file);
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, curr_pos, SEEK_SET);
    return size;
}

inline long Read_stream::get_read_pos() const {
    return read_pos;
}

inline int Read_stream::seek(int ind) {
    if (!open_flag || !file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    if (ind > get_size() || ind < 0) {
        throw Error::CAN_NOT_SEEK;
    }
    
    int res = fseek(file, ind, SEEK_SET);
    if (res != 0) {
        throw Error::CAN_NOT_SEEK;
    }

    read_pos = ind;
    fill_buffer();
    return read_pos;
}


inline char Read_stream::read_char() {
    if (!open_flag || !file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
        if (buffer_pos >= buffer_size) {
        if (feof(file)) {
            throw Error::END_OF_STREAM;
        }
        fill_buffer();
        if (buffer_size == 0) {
            throw Error::END_OF_STREAM;
        }
    }
    
    char symb = buffer[buffer_pos];
    buffer_pos++;
    read_pos++;
    return symb;
}


inline std::string Read_stream::read_word() {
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

inline std::string Read_stream::read_string() {
    std::string line;
    try {
        while(true) {
            char symb = read_char();
            if (symb == '\n') {
                break; 
            }
            line += symb;
        }
    }
    catch (const Error& e) {
        if (e != Error::END_OF_STREAM) {
            throw;
        }
    }
    return line;
}

inline std::string Read_stream::read_text() {
    std::string text;
    try {
        while(!is_end_of_stream()) {
            text += read_char();
        }
    } catch (const Error& e) {
        if (e != Error::END_OF_STREAM) {
            throw;  
        }
    }
    return text;
}