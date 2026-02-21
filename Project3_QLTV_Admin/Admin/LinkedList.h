#pragma once
#include "Node.h"

template <class DataType>
class LinkedList {
private:
    Node<DataType>* _pHead;
    Node<DataType>* _pTail;
    int _iSize;
public:
    LinkedList();
    Node<DataType>* getHead() {
        return _pHead;
    }
    void setHead(Node<DataType>* pTemp) {
        _pHead = pTemp;
    }
    Node<DataType>* getTail() {
        return _pTail;
    }
    void setTail(Node<DataType>* pTemp) {
        _pTail = pTemp;
    }
    int getSize() {
        return _iSize;
    }
    void addTail(DataType Data);
    void removeHead();
    void removeTail();
    void removeAfter(Node<DataType>* pNode);
    void SelectionSort();
    Node<DataType>* searchNode(DataType Data);
    Node<DataType>* searchPreNode(Node<DataType>* pNode);
    bool searchData(DataType Data);
    void Display();
};
template <class DataType>
LinkedList<DataType> ::LinkedList() {
    _pHead = _pTail = NULL;
    _iSize = 0;
}
template <class DataType>
void LinkedList<DataType> ::addTail(DataType Data) {
    Node<DataType>* pAdd = new Node<DataType>(Data);
    if (_pTail == NULL) _pHead = _pTail = pAdd;
    else _pTail->_pNext = pAdd, _pTail = pAdd;
    _iSize++;
    return;
}
template <class DataType>
Node<DataType>* LinkedList<DataType> ::searchNode(DataType Data) {
    Node<DataType>* p = _pHead;
    while ((p != NULL) && (p->_Data != Data)) p = p->_pNext;
    return p;
}
template <class DataType>
Node<DataType>* LinkedList<DataType> ::searchPreNode(Node<DataType>* pNode) {
    Node<DataType>* p = _pHead;
    if (_pHead == NULL || pNode == _pHead) return NULL;
    while (p != NULL) {
        if (p->getNext() == pNode) return p;
        p = p->getNext();
    }
}
template <class DataType>
bool LinkedList<DataType> ::searchData(DataType Data) {
    Node<DataType>* p = _pHead;
    while (p != NULL) {
        if (p->getData() == Data) return true;
        p = p->_pNext;
    }
    return false;
}
template <class DataType>
void LinkedList<DataType> ::Display() {
    Node<DataType>* pWalker = _pHead;
    while (pWalker != NULL) {
        pWalker->Display();
        pWalker = pWalker->_pNext;
    }
}
template <class DataType>
void LinkedList<DataType> ::removeHead() {
    if (_pHead != NULL) {
        Node<DataType>* pTemp = _pHead;
        _pHead = _pHead->_pNext;
        delete pTemp;
        if (_pHead == NULL) _pTail = NULL;
        _iSize--;
    }
}
template <class DataType>
void LinkedList<DataType> ::removeTail() {
    if (_pHead == NULL) return;
    Node<DataType>* pTemp = _pTail;
    _pTail = searchPre(_pTail);
    delete pTemp;
    if (_pTail != NULL) _pTail->_pNext = NULL;
    else _pHead = NULL;
    _iSize--;
}
template <class DataType>
void LinkedList<DataType> ::removeAfter(Node<DataType>* pNode) {
    Node<DataType>* pTemp;
    if (pNode != NULL) {
        pTemp = pNode->_pNext;
        if (pTemp != NULL) {
            if (pTemp == _pTail) _pTail = pNode;
            pNode->_pNext = pTemp->_pNext;
            delete pTemp;
        }
    }
    else removeHead();
    --_iSize;
}
template <class DataType>
void LinkedList<DataType> ::SelectionSort() {
    Node<DataType>* pMin, * p, * q;
    for (p = _pHead; p->_pNext != NULL; p = p->_pNext) {
        pMin = p;
        for (q = p->_pNext; q != NULL; q = q->_pNext) {
            if (q->_Data < pMin->_Data) pMin = q;
        }
        swap(pMin->_Data, p->_Data);
    }
}
