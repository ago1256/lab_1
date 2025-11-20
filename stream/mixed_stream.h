#pragma once
#include "stream.h"

class Mixed_stream : public Stream {
private:
    void fill_buffer() {
        if (!file || is_write_mode) return;
        buffer_size = fread(buffer, sizeof(char), BUFFER_SIZE, file);
        buffer_pos = 0;
    }
    
    void write_from_buffer() {
        if (buffer_pos > 0 && file) {
            int symb = fwrite(buffer, sizeof(char), buffer_pos, file);
            if (symb != buffer_pos) {
                errors_detection(Error::CAN_NOT_WRITE);
                throw Error::CAN_NOT_WRITE;
            }
            buffer_pos = 0;
        }
    }

    void flush() {
        stream_pos += buffer_pos;
        write_from_buffer();
        if (file) {
            fflush(file);
        }
    }
    
    void switch_to_read_mode() {
        if (is_write_mode) {
            if (buffer_pos > 0) {
                write_from_buffer();
            }
            is_write_mode = false;
            fseek(file, stream_pos, SEEK_SET);
            fill_buffer(); 
        }
    }
    
    void switch_to_write_mode() {
        if (!is_write_mode) {
            buffer_pos = buffer_size = 0;
            is_write_mode = true;
            fseek(file, stream_pos, SEEK_SET);
        }
    }

public:
    Mixed_stream(const std::string& f_name = "");
    ~Mixed_stream();

    void open() override;
    void close() override;
    int seek(int ind) override;

    void write_char(const char& value);
    void write_word(const std::string& value);
    void write_text(const std::string& value);

    char read_char();
    std::string read_word();
    std::string read_string();
    std::string read_text();

    bool is_end_of_stream() const;
    bool get_mode() const;
};

Mixed_stream::Mixed_stream(const std::string& f_name) : Stream(f_name) {}

 Mixed_stream::~Mixed_stream(){
    close();
}

void Mixed_stream::open() {
    if (open_flag) return;
    
    if (file_name.empty()) {
        errors_detection(Error::CAN_NOT_OPEN_FILE);
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    file = fopen(file_name.c_str(), "rb+"); 
    if (!file) {
        file = fopen(file_name.c_str(), "wb+");
        if (!file) {
            errors_detection(Error::CAN_NOT_OPEN_FILE);
            throw Error::CAN_NOT_OPEN_FILE;
        }
    }
    open_flag = true; 
    stream_pos = 0;
    is_write_mode = false;
    fill_buffer();
}

void Mixed_stream::close() {
     if (is_open() && file) {
        if (is_write_mode && buffer_pos > 0) {
            write_from_buffer();
        }
        
        fclose(file);
        file = nullptr;
        open_flag = false;
        buffer_pos = buffer_size = 0;
        stream_pos = 0;
        is_write_mode = false;
    }
}

int Mixed_stream::seek(int ind) {
    if (!open_flag || !file) {
        errors_detection(Error::CAN_NOT_OPEN_FILE);
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    if (is_write_mode) {
        if (buffer_pos > 0) {
            write_from_buffer();
        }
    } else {
        buffer_pos = buffer_size = 0;
    }
    
    int res = fseek(file, ind, SEEK_SET);
    if (res != 0) {
        errors_detection(Error::CAN_NOT_SEEK);
        throw Error::CAN_NOT_SEEK;
    }
    
    stream_pos = ind;
    is_write_mode = false;  
    fill_buffer();
    return stream_pos;
}

void Mixed_stream::write_char(const char& value) {
    if (!open_flag || !file) {
        errors_detection(Error::CAN_NOT_OPEN_FILE);
        throw Error::CAN_NOT_OPEN_FILE;
    }
    switch_to_write_mode();
    int symb = fwrite(&value, sizeof(char), 1, file);
    if (symb != 1) {
        errors_detection(Error::CAN_NOT_WRITE);
        throw Error::CAN_NOT_WRITE;
    }
    stream_pos++;
}

void Mixed_stream::write_word(const std::string& value) {
    if (!open_flag || !file) {
        errors_detection(Error::CAN_NOT_OPEN_FILE);
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    switch_to_write_mode();

    for(int i = 0; i < value.length(); i++) {
        if(buffer_pos >= BUFFER_SIZE) {
            stream_pos += buffer_pos;
            write_from_buffer();
        }
        buffer[buffer_pos] = value[i];
        buffer_pos++;
    }

    if(buffer_pos >= BUFFER_SIZE) {
        stream_pos += buffer_pos;
        write_from_buffer();
    }
    buffer[buffer_pos++] = ' ';
    flush();
}

void Mixed_stream::write_text(const std::string& value) {
    if (!open_flag || !file) {
        errors_detection(Error::CAN_NOT_OPEN_FILE);
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    switch_to_write_mode();

    for (int i = 0; i < value.length(); i++) {
        if (buffer_pos >= BUFFER_SIZE) {
            stream_pos += buffer_pos;
            write_from_buffer();
        }
        buffer[buffer_pos] = value[i];
        buffer_pos++;
    }
    flush();
}

char Mixed_stream::read_char() {
    if (!open_flag || !file) {
        errors_detection(Error::CAN_NOT_OPEN_FILE);
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    switch_to_read_mode();
    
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

std::string Mixed_stream::read_word() {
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

std::string Mixed_stream::read_string() {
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

std::string Mixed_stream::read_text() {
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


bool Mixed_stream::is_end_of_stream() const {
    if (!open_flag || !file) return true;
    if(is_write_mode) return false;

    if (buffer_pos < buffer_size) return false;

    int ch = fgetc(file);
    if (ch == EOF) {
        return true;
    } else {
        ungetc(ch, file);
        return false;
    }
}

bool Mixed_stream::get_mode() const { 
    return is_write_mode; 
}