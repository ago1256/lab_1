#pragma once
#include "../stream/read_stream.h"
#include "../stream/stream.h"
#include "../stream/write_stream.h"
#include "../stream/mixed_stream.h"
#include "../errors/errors.h"



void compare_read_time_buffer();
void compare_write_time_buffer();
void compare_mixed_stream_time_read();
void compare_mixed_stream_time_write();