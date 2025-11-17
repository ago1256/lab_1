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
    
    void open() override;
    void close() override;
    int seek(int ind) override;
    
    char read_char();
    std::string read_word();
    std::string read_string();
    std::string read_text();
    std::string read_binary(int size);
    
    bool is_end_of_stream() const;
};


inline Read_stream::Read_stream(const std::string& f_name) : Stream(f_name) {}

inline void Read_stream::open() {
    if (open_flag) return;
    
    if (file_name.empty()) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    file = fopen(file_name.c_str(), "rb");
    if (!file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    open_flag = true; 
    stream_pos = 0;
    is_write_mode = false;
    fill_buffer();
}

inline void Read_stream::close() {
    if (is_open() && file) {
        fclose(file);
        file = nullptr;
        open_flag = false;
        buffer_pos = buffer_size = 0;
        stream_pos = 0;
    }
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

    stream_pos = ind;
    fill_buffer();
    return stream_pos;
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
    stream_pos++;
    return symb;
}

inline std::string Read_stream::read_word() {
    std::string word;
    try {
        char symb = read_char();
        while(std::isspace(symb)) {
            symb = read_char();
        }
        while(!std::isspace(symb)) {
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
    } catch (const Error& e) {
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

inline std::string Read_stream::read_binary(int size) {
    if (!open_flag || !file) {
        throw Error::CAN_NOT_READ;
    }
    
    std::string result;
    result.resize(size);
    
    size_t bytes_read = fread(&result[0], sizeof(char), size, file);
    if (bytes_read != size && !feof(file)) {
        throw Error::CAN_NOT_READ;
    }
    
    result.resize(bytes_read);
    stream_pos += bytes_read;
    return result;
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