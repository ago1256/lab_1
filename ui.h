#pragma once
#include <stdio.h>
#include <string>

int get_int_input(const std::string& word);
char get_char_input(const std::string& word);
std::string get_word_input(const std::string& word);

void print_main_menu();
void create_stream();
void delete_stream();
void read_stream_operations();
void write_stream_operations();
void mixed_stream_operations();
void stream_operations_menu();
void run();