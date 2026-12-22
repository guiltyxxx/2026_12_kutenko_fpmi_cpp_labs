#include "vector_impl.h"

#include <stdexcept>
#include <ostream>

Vector::Vector() {
    data = nullptr;
    size = 0;
    capacity = 0;
}

Vector::Vector(std::size_t size) {
    this->size = size;
    capacity = size;
    data = (capacity == 0) ? nullptr : new int[capacity]{};
}

Vector::Vector(std::initializer_list<int> list) {
    size = list.size();
    capacity = size;
    data = (capacity == 0) ? nullptr : new int[capacity];

    std::size_t i = 0;
    for (int value : list) {
        data[i] = value;
        ++i;
    }
}

Vector::Vector(const Vector& other) {
    size = other.size;
    capacity = size;
    data = (capacity == 0) ? nullptr : new int[capacity];

    for (std::size_t i = 0; i < size; ++i) {
        data[i] = other.data[i];
    }
}

Vector& Vector::operator=(const Vector& other) {
    if (this == &other) {
        return *this;
    }

    int* new_data = (other.size == 0) ? nullptr : new int[other.size];

    for (std::size_t i = 0; i < other.size; ++i) {
        new_data[i] = other.data[i];
    }

    delete[] data;

    data = new_data;
    size = other.size;
    capacity = other.size;

    return *this;
}

Vector::~Vector() {
    delete[] data;
}

void Vector::Swap(Vector& other) {
    int* temp_data = data;
    data = other.data;
    other.data = temp_data;

    std::size_t temp_size = size;
    size = other.size;
    other.size = temp_size;

    std::size_t temp_capacity = capacity;
    capacity = other.capacity;
    other.capacity = temp_capacity;
}

int& Vector::operator[](std::size_t index) {
    return data[index];
}

const int& Vector::operator[](std::size_t index) const {
    return data[index];
}

int& Vector::At(std::size_t index) {
    if (index >= size) {
        throw std::out_of_range("Index out of range");
    }

    return data[index];
}

const int& Vector::At(std::size_t index) const {
    if (index >= size) {
        throw std::out_of_range("Index out of range");
    }

    return data[index];
}

std::size_t Vector::Size() const {
    return size;
}

std::size_t Vector::Capacity() const {
    return capacity;
}

void Vector::PushBack(int value) {
    if (size == capacity) {
        std::size_t new_capacity = (capacity == 0) ? 2 : capacity * 2;
        Reserve(new_capacity);
    }

    data[size] = value;
    ++size;
}

void Vector::PopBack() {
    if (size > 0) {
        --size;
    }
}

void Vector::Clear() {
    size = 0;
}

void Vector::Reserve(std::size_t new_capacity) {
    if (new_capacity <= capacity) {
        return;
    }

    int* new_data = new int[new_capacity];

    for (std::size_t i = 0; i < size; ++i) {
        new_data[i] = data[i];
    }

    delete[] data;

    data = new_data;
    capacity = new_capacity;
}

std::ostream& operator<<(std::ostream& out, const Vector& vector) {
    out << "[";

    for (std::size_t i = 0; i < vector.size; ++i) {
        if (i > 0) {
            out << ", ";
        }

        out << vector.data[i];
    }

    out << "]";

    return out;
}
