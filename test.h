#pragma once
#include"read_stream.h"
#include"write_stream.h"
#include"mixed_stream.h"

//test Read_stream
void test_read_stream_open_close();
void test_read_stream_read_char();
void test_read_stream_read_word();
void test_read_stream_read_line();
void test_read_stream_seek();
void test_read_stream_get_size();
void test_read_stream_is_end_of_stream();
void test_read_stream_get_read_pos();
void test_read_stream_errors();
void test_read_stream_empty_file();
void test_read_stream_buffer_operations();

//test Write_stream
void test_write_stream_open_close();
void test_write_stream_write_symb();
void test_write_stream_write_word();
void test_write_stream_write_string();
void test_write_stream_seek();
void test_write_stream_get_size();
void test_write_stream_get_write_pos();
void test_write_stream_errors();
void test_write_stream_buffer_operations();
void run_all_write_stream_tests();

//test Mixed_stream
void test_mixed_stream_open_close();
void test_mixed_stream_write_read_char();
void test_mixed_stream_write_read_string();
void test_mixed_stream_write_read_word();
void test_mixed_stream_seek();
void test_mixed_stream_get_size();
void test_mixed_stream_is_end_of_stream();
void test_mixed_stream_get_pos();
void test_mixed_stream_errors();
void test_mixed_stream_empty_file();
void test_mixed_stream_buffer_operations();
void test_mixed_stream_mode_switching();
void test_mixed_stream_overwrite();