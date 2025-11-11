#pragma once
#include <iostream>
#include <stdio.h>
#include <string>
#include <cstdio>
#include "errors.h"

class Write_stream {
private:
    std::string file_name;
    FILE* file;
    bool open_flag;
    
    static const int BUFFER_SIZE = 500;
    char buffer[BUFFER_SIZE];
    int buffer_pos;
    int buffer_size;
    int write_pos;

    void write_from_buffer() {
        if (buffer_pos > 0 && file) {
            int symb = fwrite(buffer, sizeof(char), buffer_pos, file);
            if (symb != buffer_pos) {
                throw Error::CAN_NOT_WRITE;
            }
            buffer_pos = 0;
        }
    }

    void flush() {
        write_pos+=buffer_pos;
        write_from_buffer();
        if (file) {
            fflush(file);
        }
    }

 
public:
    Write_stream(const std::string& f_name = "");
    bool is_open() const;
    void open();
    void close();
    bool is_end_of_stream() const;
    long get_size() const;
    long get_write_pos() const;//unsigned long?
    int seek(int ind);
    void write_char(char value);
    void write_word(const std::string& value);
    void write_string(const std::string& value);
    ~Write_stream();
};

inline Write_stream::Write_stream(const std::string& f_name){
    file = nullptr;
    open_flag = false;
    file_name = f_name;
    buffer_pos = 0;
    buffer_size = 0;
    write_pos = 0;
}

inline bool Write_stream::is_open() const{
    return open_flag;
}

inline Write_stream::~Write_stream() {
    close();
}

inline void Write_stream::open() {
    if (open_flag) return;
    
    if (file_name.empty()) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    file = fopen(file_name.c_str(), "w");
    if (!file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    open_flag = true;
    write_pos = 0;
    buffer_pos = 0;
}

inline void Write_stream::close() {
    write_from_buffer();
    if (is_open() && file) {
        fclose(file);
        file = nullptr;
        open_flag = false;
        buffer_pos = 0;
        buffer_size = 0;
        write_pos = 0;
    }
}

inline bool Write_stream::is_end_of_stream() const{
    return false;
} 

inline long Write_stream::get_size() const{
    if (!open_flag || !file) {
        return 0;
    }
    
    long curr_pos = ftell(file);
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, curr_pos, SEEK_SET);
    return size;
}

inline long Write_stream::get_write_pos() const{
    return write_pos;
}

inline int Write_stream::seek(int ind) {
    if (!open_flag || !file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    write_from_buffer();
    
    int res = fseek(file, ind, SEEK_SET);
    if (res != 0 ) {
        throw Error::CAN_NOT_SEEK;
    }
    
    write_pos = ind;
    return write_pos;
}

//бессмысленно делать используя буфер
inline void Write_stream::write_char(char value) {
    if (!open_flag || !file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    int symb = fwrite(&value, sizeof(char), 1, file);
    if (symb != 1) {
        throw Error::CAN_NOT_WRITE;
    }
    write_pos++;
}

inline void Write_stream::write_word(const std::string& value) {
    if (!open_flag || !file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }

    for(int i = 0; i<value.length();  i++){
        if(buffer_pos >= BUFFER_SIZE){
            write_pos+=buffer_pos;
            write_from_buffer();
        }
        buffer[buffer_pos] = value[i];
        buffer_pos++;
    }
    if(buffer_pos >= BUFFER_SIZE){
        write_pos += buffer_pos;
        write_from_buffer();
    }
    buffer[buffer_pos++] = ' ';
    
    flush();
}

inline void Write_stream::write_string(const std::string& value) {
    if (!open_flag || !file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }

    for (int i = 0; i < value.length(); i++) {
        if (buffer_pos >= BUFFER_SIZE) {
            write_pos += buffer_pos;
            write_from_buffer();
        }
        buffer[buffer_pos] = value[i];
        buffer_pos++;
    }
    
    if (buffer_pos >= BUFFER_SIZE) {
        write_pos += buffer_pos;
        write_from_buffer();
    }
    buffer[buffer_pos++] = '\n';
    
    flush();
}
