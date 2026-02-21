#pragma once
template <class DataType>
class LinkedList;

template<class DataType>
class Node {
    friend LinkedList<DataType>;
private:
    Node* _pNext;
    DataType _Data;
public:
    Node() {
        _pNext = NULL;
    }
    Node(DataType data) {
        _pNext = NULL;
        _Data = data;
    }
    DataType getData() {
        return _Data;
    }
    void setData(DataType res) {
        _Data = res;
    }
    Node* getNext() {
        return _pNext;
    }
    void getNext(Node<DataType>* res) {
        _pNext = res;
    }
    void Display() {
        cout << this->getData();
    }
    bool operator == (Node<DataType>* p) {
        return this->getData() == p->getData();
    }
};