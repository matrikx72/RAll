#include <iostream>
#include <stdexcept>
#include <cstddef>
#include <algorithm> 

class SmartArray {
private:
    int* m_data;
    std::size_t m_capacity;
    std::size_t m_size;

public:

    explicit SmartArray(std::size_t initial_capacity = 1) 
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
            std::size_t new_cap = (m_capacity == 0) ? 1 : m_capacity * 2; 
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
        if (this == &other) {
            return *this;
        }

        if (m_capacity < other.m_size) {
            delete[] m_data;
            m_capacity = other.m_size;
            m_data = new int[m_capacity];
        }

        m_size = other.m_size;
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

    void print() const {
        std::cout << "Array (size: " << m_size << ", capacity: " << m_capacity << "): [ ";
        for (std::size_t i = 0; i < m_size; ++i) {
            std::cout << m_data[i] << (i == m_size - 1 ? "" : ", ");
        }
        std::cout << " ]" << std::endl;
    }
};

int main() {
    std::cout << "--- Task 2: Smart Array Copying ---" << std::endl;

    try {
        std::cout << "\nCreating arr:" << std::endl;
        SmartArray arr(3); 
        arr.add_element(1);
        arr.add_element(4);
        arr.add_element(155);
        arr.print();

        std::cout << "\nCreating new_array:" << std::endl;
        SmartArray new_array(2);
        new_array.add_element(44);
        new_array.add_element(34);
        new_array.print();

        std::cout << "\nAssigning new_array to arr..." << std::endl;
        arr = new_array;
        std::cout << "arr after assignment:" << std::endl;
        arr.print();
        std::cout << "new_array (should be unchanged):" << std::endl;
        new_array.print();

        std::cout << "\nCreating copied_arr as a copy of arr..." << std::endl;
        SmartArray copied_arr = arr;
        std::cout << "copied_arr:" << std::endl;
        copied_arr.print();

        std::cout << "\nCreating arr3 using move constructor from new_array..." << std::endl;
        SmartArray arr3 = std::move(new_array);
        std::cout << "arr3:" << std::endl;
        arr3.print();
        std::cout << "new_array after move (should be empty):" << std::endl;
        new_array.print();

        std::cout << "\nCreating arr4 and moving resources from arr3 to arr4..." << std::endl;
        SmartArray arr4(1);
        arr4 = std::move(arr3);
        std::cout << "arr4 after move assignment:" << std::endl;
        arr4.print();
        std::cout << "arr3 after move assignment (should be empty):" << std::endl;
        arr3.print();

        std::cout << "\nTesting get_element:" << std::endl;
        SmartArray test_get(5);
        test_get.add_element(10);
        test_get.add_element(20);
        std::cout << "Element at index 0: " << test_get.get_element(0) << std::endl;
        std::cout << "Element at index 1: " << test_get.get_element(1) << std::endl;

    }
    catch (const std::exception& ex) {
        std::cerr << "Exception caught: " << ex.what() << std::endl;
    }

    std::cout << "\n--- End of Program ---" << std::endl;
    return 0;
}