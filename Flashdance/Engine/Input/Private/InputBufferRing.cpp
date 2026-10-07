#include <InputBufferRing.h>


template <typename T>
InputBufferRing<T>::InputBufferRing(unsigned int size) : size(size){
    current = 0;
}

template <typename T>
void InputBufferRing<T>::Push(float value)
{
    buffer.at(current) = value;
    ++current;
}

template <typename T>
float Sum() {

}

template <typename T>
float Average() {
    float result;
    for (int i = 0 ; i < size ; ++i){
        result += buffer.at(i);
    }
    result /= size;

    return result;
}
