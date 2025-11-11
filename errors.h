#pragma once

#include<iostream>
#include <stdexcept>
#include <string>

enum class Error{
    END_OF_STREAM = 1,
    NOT_OPEN_STREAM = 2,
    CAN_NOT_SEEK = 3,
    CAN_NOT_OPEN_FILE = 4,
    CAN_NOT_READ = 5,
    CAN_NOT_WRITE = 6,
    UNEXPECTED_ERROR = 7,
};

void errors_detection(Error error);

