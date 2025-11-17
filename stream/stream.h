#pragma once
#include <iostream>
#include <string>
#include <cstdio>
#include "../errors/errors.h"

class Stream {
protected:
    std::string file_name;
    FILE* file;
    bool open_flag;
    int stream_pos;
    bool is_write_mode;

    static const int BUFFER_SIZE = 500;
    char buffer[BUFFER_SIZE];
    int buffer_pos;
    int buffer_size;
    
public:
    Stream(const std::string& f_name = "");
    virtual ~Stream() = default;
    
    virtual void open() = 0;
    virtual void close() = 0;
    virtual int seek(int ind) = 0;

    bool is_open() const;
    long get_size() const;
    long get_pos() const;
};

inline Stream::Stream(const std::string& f_name) 
    : file_name(f_name), file(nullptr), open_flag(false),
      stream_pos(0), is_write_mode(false),
      buffer_pos(0), buffer_size(0) {
}

inline bool Stream::is_open() const {
    return open_flag;
}

inline long Stream::get_size() const {
    if (!open_flag || !file) return 0;
    
    long current_pos = ftell(file);
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, current_pos, SEEK_SET);
    return size;
}

inline long Stream::get_pos() const {
    return stream_pos;
}