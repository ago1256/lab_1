#pragma once
#include "stream.h"

class Write_stream : public Stream {
private:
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
        stream_pos += buffer_pos;
        write_from_buffer();
        if (file) {
            fflush(file);
        }
    }

public:
    Write_stream(const std::string& f_name = "");
    ~Write_stream();
    
    void open() override;
    void close() override;
    int seek(int ind) override;
    
    void write_char(char value);
    void write_word(const std::string& value);
    void write_text(const std::string& value);
    void write_binary(const std::string& data);  
    
    bool is_end_of_stream() const;
};


inline Write_stream::Write_stream(const std::string& f_name) : Stream(f_name) {}

inline Write_stream::~Write_stream() {
    close();
}

inline void Write_stream::open() {
    if (open_flag) return;
    
    if (file_name.empty()) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    file = fopen(file_name.c_str(), "wb");
    if (!file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    open_flag = true;
    stream_pos = 0;
    buffer_pos = 0;
    is_write_mode = true;
}

inline void Write_stream::close() {
    write_from_buffer();
    if (is_open() && file) {
        fclose(file);
        file = nullptr;
        open_flag = false;
        buffer_pos = 0;
        buffer_size = 0;
        stream_pos = 0;
    }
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
    
    stream_pos = ind;
    return stream_pos;
}

inline void Write_stream::write_char(char value) {
    if (!open_flag || !file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }
    
    int symb = fwrite(&value, sizeof(char), 1, file);
    if (symb != 1) {
        throw Error::CAN_NOT_WRITE;
    } 
    stream_pos++;
}


inline void Write_stream::write_word(const std::string& value) {
    if (!open_flag || !file) {
        throw Error::CAN_NOT_OPEN_FILE;
    }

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

inline void Write_stream::write_text(const std::string& value) {
    if (!open_flag || !file) {
        throw Error::CAN_NOT_WRITE;
    }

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



inline void Write_stream::write_binary(const std::string& data) {
    if (!open_flag || !file) {
        throw Error::CAN_NOT_WRITE;
    }
    
    size_t bytes_written = fwrite(data.data(), sizeof(char), data.size(), file);
    if (bytes_written != data.size()) {
        throw Error::CAN_NOT_WRITE;
    }
    stream_pos += bytes_written;
}


inline bool Write_stream::is_end_of_stream() const {
    return false;
}