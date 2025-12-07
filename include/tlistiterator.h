#pragma once

#include <iostream>
#include "tlistnode.h"

template <class T>
class TListIterator
{
protected:
    TListNode<T>* node;

public:
    TListIterator();
    TListIterator(TListNode<T>* node);
    TListIterator(const TListIterator<T>& other);

    T& operator*();
    T* operator->();

    TListIterator<T>& operator++();    // Префиксный инкремент
    TListIterator<T> operator++(int);  // Постфиксный инкремент
    TListIterator<T>& operator--();    // Префиксный декремент
    TListIterator<T> operator--(int);  // Постфиксный декремент

    bool operator==(const TListIterator<T>& li) const;
    bool operator!=(const TListIterator<T>& li) const;

    TListNode<T>* GetNode() const { return node; }
};

// Конструкторы
template<class T>
inline TListIterator<T>::TListIterator() : node(nullptr)
{
}

template<class T>
inline TListIterator<T>::TListIterator(TListNode<T>* node) : node(node)
{
}

template<class T>
inline TListIterator<T>::TListIterator(const TListIterator<T>& other) : node(other.node)
{
}

template<class T>
inline TListIterator<T>& TListIterator<T>::operator++()
{
    if (node != nullptr) 
    {
        node = node->GetRight();
    }
    return *this;
}

template<class T>
inline TListIterator<T> TListIterator<T>::operator++(int)
{
    TListIterator<T> temp = *this;
    if (node != nullptr) 
    {
        node = node->GetRight();
    }
    return temp;
}

template<class T>
inline TListIterator<T>& TListIterator<T>::operator--()
{
    if (node != nullptr) 
    {
        node = node->GetLeft();
    }
    return *this;
}

template<class T>
inline TListIterator<T> TListIterator<T>::operator--(int)
{
    TListIterator<T> temp = *this;
    if (node != nullptr) 
    {
        node = node->GetLeft();
    }
    return temp;
}

template<class T>
inline bool TListIterator<T>::operator==(const TListIterator<T>& li) const
{
    return node == li.node;
}

template<class T>
inline bool TListIterator<T>::operator!=(const TListIterator<T>& li) const
{
    return node != li.node;
}