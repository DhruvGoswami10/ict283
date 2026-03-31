// Vector.h - Vector template class definition and implementation
// Template classes must have everything in the .h file.
// author Dhruv

#ifndef VECTOR_H
#define VECTOR_H

    /**
     * @class Vector
     * @brief A generic dynamic array template class
     *
     * Encapsulates a dynamic array on the heap. Supports automatic
     * resizing when full. Implements the Rule of 3 (copy constructor,
     * assignment operator, destructor) because heap memory is used.
     * Does not depend on any application-specific data types.
     *
     * @author Dhruv
     * @version 01
     * @date 10/02/2026
     */
template <class T>
class Vector {
public:

        /**
         * @brief Default constructor
         *
         * Creates a Vector with initial capacity of 10.
         */
    Vector();

        /**
         * @brief Destructor
         *
         * Frees the heap memory used by the dynamic array.
         */
    ~Vector();

        /**
         * @brief Copy constructor (Rule of 3)
         *
         * Creates a deep copy of another Vector.
         *
         * @param other - the Vector to copy from
         */
    Vector(const Vector<T>& other);

        /**
         * @brief Assignment operator (Rule of 3)
         *
         * Deep copies another Vector into this one.
         *
         * @param other - the Vector to copy from
         * @return Vector<T>& - reference to this Vector
         */
    Vector<T>& operator=(const Vector<T>& other);

        /**
         * @brief Access element at index (read/write)
         *
         * @param index - the position to access
         * @return T& - reference to the element
         * @pre index must be >= 0 and < GetSize()
         */
    T& operator[](int index);

        /**
         * @brief Access element at index (read-only)
         *
         * @param index - the position to access
         * @return const T& - const reference to the element
         * @pre index must be >= 0 and < GetSize()
         */
    const T& operator[](int index) const;

        /**
         * @brief Gets the number of elements stored
         * @return int - the current size
         */
    int GetSize() const;

        /**
         * @brief Gets the current capacity of the array
         * @return int - the capacity
         */
    int GetCapacity() const;

        /**
         * @brief Adds an element to the end
         *
         * Resizes the array if full (doubles capacity).
         *
         * @param value - the element to add
         */
    void Append(const T& value);

private:
        /// Pointer to the dynamic array on the heap
    T* data;
        /// Number of elements currently stored
    int size;
        /// Current capacity of the array
    int capacity;

        /**
         * @brief Resizes the internal array to a new capacity
         * @param newCapacity - the new capacity
         */
    void Resize(int newCapacity);
};

// ===================== Implementation =====================

template <class T>
Vector<T>::Vector() : data(new T[10]), size(0), capacity(10)
{
}

template <class T>
Vector<T>::~Vector()
{
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
}

template <class T>
Vector<T>::Vector(const Vector<T>& other)
    : data(new T[other.capacity]), size(other.size), capacity(other.capacity)
{
    for (int i = 0; i < size; i++)
        data[i] = other.data[i];
}

template <class T>
Vector<T>& Vector<T>::operator=(const Vector<T>& other)
{
    if (this != &other)
    {
        delete[] data;

        capacity = other.capacity;
        size = other.size;
        data = new T[capacity];

        for (int i = 0; i < size; i++)
            data[i] = other.data[i];
    }
    return *this;
}

template <class T>
T& Vector<T>::operator[](int index)
{
    return data[index];
}

template <class T>
const T& Vector<T>::operator[](int index) const
{
    return data[index];
}

template <class T>
int Vector<T>::GetSize() const
{
    return size;
}

template <class T>
int Vector<T>::GetCapacity() const
{
    return capacity;
}

template <class T>
void Vector<T>::Append(const T& value)
{
    if (size >= capacity)
        Resize(capacity * 2);

    data[size] = value;
    size++;
}

template <class T>
void Vector<T>::Resize(int newCapacity)
{
    T* newData = new T[newCapacity];

    for (int i = 0; i < size; i++)
        newData[i] = data[i];

    delete[] data;
    data = newData;
    capacity = newCapacity;
}

#endif // VECTOR_H
