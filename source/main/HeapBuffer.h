#pragma once

#include "common.h"

template <typename data_type>
class HeapBuffer
{
protected:
    data_type* m_data;
    unsigned int m_data_count;
    unsigned int m_max_data_count;
    unsigned int m_reserve_interval;
    bool m_lasting_lifetime;

    void M_ExpandReserve();

public:
    explicit HeapBuffer(unsigned int num_objects_reserve, bool lasting_lifetime = false);
    ~HeapBuffer();

    data_type& operator[] (unsigned int index) const;

    void push(data_type insert_object);
    data_type* data() const;
};

// -------------------- Constructors/Destructor --------------------

template <typename data_type>
HeapBuffer<data_type>::HeapBuffer(const unsigned int num_objects_reserve, const bool lasting_lifetime)

    : m_data(new data_type[num_objects_reserve])
    , m_data_count(0)
    , m_max_data_count(num_objects_reserve)
    , m_reserve_interval(num_objects_reserve)
    , m_lasting_lifetime(lasting_lifetime)
{}
template <typename data_type>
HeapBuffer<data_type>::~HeapBuffer() { if (!m_lasting_lifetime) { delete[] m_data; } }

// -------------------- Operators --------------------

template <typename data_type>
data_type& HeapBuffer<data_type>::operator[](const unsigned int index) const { return m_data[index]; }

// -------------------- General Methods --------------------

template <typename data_type>
void HeapBuffer<data_type>::M_ExpandReserve()
{
    data_type* new_data{ new data_type[m_max_data_count += m_reserve_interval] };
    for (unsigned int i{ 0 }; i < m_data_count; i++) { new_data[i] = m_data[i]; }
    delete[] m_data;
    m_data = new_data;
}
template <typename data_type>
void HeapBuffer<data_type>::push(data_type insert_object)
{
    if (m_data_count == m_max_data_count) { this->M_ExpandReserve(); }
    m_data[m_data_count++] = insert_object;
}
template <typename data_type>
data_type* HeapBuffer<data_type>::data() const { return m_data; }