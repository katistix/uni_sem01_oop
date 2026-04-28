//
// Created by paultal on 02.04.2026.
//

#ifndef LAB07_CUSTOMVECTOR_H
#define LAB07_CUSTOMVECTOR_H


#define SCALE_FACTOR 2

template <typename  T> class CustomVector
{
private:
    T* data;

    int m_size;
    int m_capacity;

    void resize()
    {
        this->m_capacity *= SCALE_FACTOR;

        T* new_data = new T[this->m_capacity];

        for (int i = 0; i < this->m_size; i++)
        {
            new_data[i] = this->data[i];
        }
        delete[] this->data;

        this->data = new_data;
    }
public:
    CustomVector()
    {
        this->m_size = 0;
        this->m_capacity = 1;
        this->data = new T[this->m_capacity];
    }

    // copy constructor
    CustomVector(const CustomVector& other)
    {
        this->m_size = other.m_size;
        this->m_capacity = other.m_capacity;
        this->data = new T[this->m_capacity];
        for (int i = 0; i < this->m_size; i++)
            this->data[i] = other.data[i];
    }

    CustomVector& operator=(const CustomVector& other)
    {
        if (this == &other) return *this;
        delete[] this->data;
        this->m_size = other.m_size;
        this->m_capacity = other.m_capacity;
        this->data = new T[this->m_capacity];
        for (int i = 0; i < this->m_size; i++)
        {
            this->data[i] = other.data[i];
        }
        return *this;
    }

    // Move constructor
    CustomVector(CustomVector&& other) noexcept
    {
        this->data = other.data;
        this->m_size = other.m_size;
        this->m_capacity = other.m_capacity;
        other.data = nullptr;
        other.m_size = 0;
        other.m_capacity = 0;
    }

    // Move assignment
    CustomVector& operator=(CustomVector&& other) noexcept
    {
        if (this == &other) return *this;
        delete[] this->data;
        this->data = other.data;
        this->m_size = other.m_size;
        this->m_capacity = other.m_capacity;
        other.data = nullptr;
        other.m_size = 0;
        other.m_capacity = 0;
        return *this;
    }

    ~CustomVector()
    {
        delete[] this->data;
    }

    void add(T new_element)
    {
        if (this->m_size == this->m_capacity) resize();

        this->data[m_size] = new_element;
        m_size++;
    }

    void remove_index(const int index)
    {
        for (int i = index; i < this->m_size - 1; i++)
        {
            this->data[i] = this->data[i + 1];
        }
        --this->m_size;
    }

    [[nodiscard]] int get_size() const
    {
        return this->m_size;
    }

    [[nodiscard]] int size() const
    {
        return this->m_size;
    }

    T& get_by_index(int index) const
    {
        return this->data[index];
    }

    T& get(int index) const
    {
        return this->data[index];
    }

    // Iterator
    class Iterator
    {
    private:
        T* ptr;
    public:
        explicit Iterator(T* p) : ptr(p) {}

        T& operator*() { return *ptr; }
        Iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const Iterator& other) const { return ptr != other.ptr; }
    };

    Iterator begin() { return Iterator(this->data); }
    Iterator end() { return Iterator(this->data + this->m_size); }
    Iterator begin() const { return Iterator(this->data); }
    Iterator end() const { return Iterator(this->data + this->m_size); }

};


#endif //LAB07_CUSTOMVECTOR_H
