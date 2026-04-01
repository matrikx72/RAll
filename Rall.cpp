#include <iostream>
#include <stdexcept>
#include <cstddef>

class SmartArray {
private:
    int* m_data;
    std::size_t m_capacity;
    std::size_t m_size;

public:
    
    explicit SmartArray(std::size_t initial_capacity)
        : m_data(nullptr),
        m_capacity((initial_capacity > 0) ? initial_capacity : 1),
        m_size(0)
    {
        m_data = new int[m_capacity];
    }

    ~SmartArray() {
        delete[] m_data;
    }

    void add_element(int value) {
        if (m_size == m_capacity) {
            std::size_t new_cap = m_capacity * 2;
            int* new_data = new int[new_cap];
            for (std::size_t i = 0; i < m_size; ++i) {
                new_data[i] = m_data[i];
            }
            delete[] m_data;
            m_data = new_data;
            m_capacity = new_cap;
        }
        m_data[m_size++] = value;
    }

    int get_element(std::size_t index) const {
        if (index >= m_size) {
            throw std::out_of_range("Index out of range");
        }
        return m_data[index];
    }

    SmartArray(const SmartArray& other)
        : m_data(nullptr),
        m_capacity(other.m_capacity),
        m_size(other.m_size)
    {
        m_data = new int[m_capacity];
        for (std::size_t i = 0; i < m_size; ++i)
            m_data[i] = other.m_data[i];
    }

    SmartArray& operator=(const SmartArray& other) {
        if (this == &other) return *this;
        delete[] m_data;
        m_capacity = other.m_capacity;
        m_size = other.m_size;
        m_data = new int[m_capacity];
        for (std::size_t i = 0; i < m_size; ++i)
            m_data[i] = other.m_data[i];
        return *this;
    }

    SmartArray(SmartArray&& other) noexcept
        : m_data(other.m_data),
        m_capacity(other.m_capacity),
        m_size(other.m_size)
    {
        other.m_data = nullptr;
        other.m_capacity = 0;
        other.m_size = 0;
    }

    SmartArray& operator=(SmartArray&& other) noexcept {
        if (this != &other) {
            delete[] m_data;
            m_data = other.m_data;
            m_capacity = other.m_capacity;
            m_size = other.m_size;

            other.m_data = nullptr;
            other.m_capacity = 0;
            other.m_size = 0;
        }
        return *this;
    }
};

int main() {
    try {
        SmartArray arr(5);
        arr.add_element(1);
        arr.add_element(4);
        arr.add_element(155);
        arr.add_element(14);
        arr.add_element(15);
        std::cout << arr.get_element(1) << std::endl;
    }
    catch (const std::exception& ex) {
        std::cout << ex.what() << std::endl;
    }

    return 0;
}