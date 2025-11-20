#include"errors.h"
#include<stdio.h>
#include<iostream>


void errors_detection(Error error) {
    if(error == Error::END_OF_STREAM){
        std::cout << "Конец потока.\n";
    }
    if(error == Error::NOT_OPEN_STREAM){
        std::cout << "Поток не открыт.\n";
    }
    if(error == Error::CAN_NOT_SEEK){
        std::cout << "Невозможно перейти на заданную позицию.\n";
    }
     if(error == Error::CAN_NOT_OPEN_FILE){
        std::cout << "Невозможно открыть файл.\n";
    }
     if(error == Error::CAN_NOT_READ){
        std::cout << "Невозможно прочитать символ.\n";
    }
    if(error == Error::CAN_NOT_WRITE){
        std::cout << "Невозможно записать символ.\n";
    }
    if(error == Error::UNEXPECTED_ERROR){
        std::cout << "Непредвиденная ошибка.\n";
    }
}

