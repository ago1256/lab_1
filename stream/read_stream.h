#pragma once
#include "stream.h"

class Read_stream : public Stream {
private:

    void fill_buffer() {
        if (!file) return;
        buffer_size = fread(buffer, sizeof(char), BUFFER_SIZE, file);
        buffer_pos = 0;
    }

public:
    Read_stream(const std::string& f_name = "");
    ~Read_stream();
    
    void open() override;
    void close() override;
    int seek(int ind) override;
    
    char read_char();
    std::string read_word();
    std::string read_string();
    std::string read_text();
    
    bool is_end_of_stream() const;
};


Read_stream::Read_stream(const std::string& f_name) : Stream(f_name) {}

 Read_stream::~Read_stream(){
    close();
}

void Read_stream::open() {
    if (open_flag) return;
    
    if (file_name.empty()) {
        errors_detection(Error::CAN_NOT_OPEN_FILE);
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    file = fopen(file_name.c_str(), "rb");
    if (!file) {
        errors_detection(Error::CAN_NOT_OPEN_FILE);
        throw Error::CAN_NOT_OPEN_FILE;
    }
    open_flag = true; 
    stream_pos = 0;
    is_write_mode = false;
    fill_buffer();
}

void Read_stream::close() {
    if (is_open() && file) {
        fclose(file);
        file = nullptr;
        open_flag = false;
        buffer_pos = buffer_size = 0;
        stream_pos = 0;
    }
}

int Read_stream::seek(int ind) {
    if (!open_flag || !file) {
        errors_detection(Error::CAN_NOT_OPEN_FILE);
        throw Error::CAN_NOT_OPEN_FILE;
    }
    if (ind > get_size() || ind < 0) {
        errors_detection(Error::CAN_NOT_SEEK);
        throw Error::CAN_NOT_SEEK;
    }
    
    int res = fseek(file, ind, SEEK_SET);
    if (res != 0) {
        errors_detection(Error::CAN_NOT_SEEK);
        throw Error::CAN_NOT_SEEK;
    }

    stream_pos = ind;
    fill_buffer();
    return stream_pos;
}

char Read_stream::read_char() {
    if (!open_flag || !file) {
        errors_detection(Error::CAN_NOT_OPEN_FILE);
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
    stream_pos++;
    return symb;
}


std::string Read_stream::read_word() {
    std::string word;
    
    std::string stop_chars = " \t\n\r.,!?;:'\"()–";
    
    try {
        char symb = read_char();
        
        while(stop_chars.find(symb) != -1) {
            symb = read_char();
        }
        
        while(stop_chars.find(symb) == -1) {
            word += symb;
            symb = read_char();
        }
        
    } catch (const Error& e) {
        if (e != Error::END_OF_STREAM) {
            throw;
        }
    }
    return word;
}
std::string Read_stream::read_string() {
    std::string line;
    try {
        while(true) {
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

std::string Read_stream::read_text() {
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

bool Read_stream::is_end_of_stream() const {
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

