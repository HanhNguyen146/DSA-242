#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include "list/XArrayList.h"
#include "list/DLinkedList.h"
#include <sstream>
#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <vector>
#include <algorithm>

using namespace std;

// -------------------- List1D --------------------
template <typename T>
class List1D
{
private:
    IList<T> *pList;

public:
    List1D();
    List1D(int num_elements);
    List1D(const T *array, int num_elements);
    List1D(const List1D<T> &other);
    virtual ~List1D();

    int size() const;
    T get(int index) const;
    void set(int index, T value);
    void add(const T &value);
    void remove(int index);
    string toString() const;

    template <typename U>
    friend ostream &operator<<(ostream &os, const List1D<U> &list);
};

// -------------------- List2D --------------------
template <typename T>
class List2D
{
private:
    IList<IList<T> *> *pMatrix;

public:
    List2D();
    List2D(List1D<T> *array, int num_rows);
    List2D(const List2D<T> &other);
    virtual ~List2D();

    int rows() const;
    void addRow(const List1D<T> &row);
    void removeRow(int index);
    void setRow(int rowIndex, const List1D<T> &row);
    T get(int rowIndex, int colIndex) const;
    List1D<T> getRow(int rowIndex) const;
    string toString() const;

    template <typename U>
    friend ostream &operator<<(ostream &os, const List2D<U> &matrix);
};

struct InventoryAttribute
{
    string name;
    double value;
    InventoryAttribute() : name(""), value(0.0) {}
    InventoryAttribute(const string &name, double value) : name(name), value(value) {}
    string toString() const { return name + ": " + to_string(value); }
    bool operator==(const InventoryAttribute &rhs) const
    {
        return name == rhs.name && value == rhs.value;
    }
    friend ostream &operator<<(ostream &os, const InventoryAttribute &attr)
    {
        os << attr.toString();
        return os;
    }
};

// -------------------- InventoryManager --------------------
class InventoryManager
{
private:
    List2D<InventoryAttribute> attributesMatrix;
    List1D<string> productNames;
    List1D<int> quantities;

public:
    InventoryManager();
    InventoryManager(const List2D<InventoryAttribute> &matrix,
                     const List1D<string> &names,
                     const List1D<int> &quantities);
    InventoryManager(const InventoryManager &other);

    int size() const;
    List1D<InventoryAttribute> getProductAttributes(int index) const;
    string getProductName(int index) const;
    int getProductQuantity(int index) const;
    void updateQuantity(int index, int newQuantity);
    void addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity);
    void removeProduct(int index);

    List1D<string> query(string attributeName, const double &minValue,
                         const double &maxValue, int minQuantity, bool ascending) const;

    void removeDuplicates();

    static InventoryManager merge(const InventoryManager &inv1,
                                  const InventoryManager &inv2);

    void split(InventoryManager &section1,
               InventoryManager &section2,
               double ratio) const;

    List2D<InventoryAttribute> getAttributesMatrix() const;
    List1D<string> getProductNames() const;
    List1D<int> getQuantities() const;
    string toString() const;
};

// -------------------- List1D Method Definitions --------------------
template <typename T>
List1D<T>::List1D()
{
    // TODO
    pList = new DLinkedList<T>();
}

template <typename T>
List1D<T>::List1D(int num_elements)
{
    // TODO
    pList = new DLinkedList<T>();
    for (int i = 0; i < num_elements; i++)
        pList->add(T());
}

template <typename T>
List1D<T>::List1D(const T *array, int num_elements)
{
    // TODO
    pList = new DLinkedList<T>();
    for (int i = 0; i < num_elements; i++)
        pList->add(array[i]);
}

template <typename T>
List1D<T>::List1D(const List1D<T> &other)
{
    // TODO
    pList = new DLinkedList<T>();
    for (int i = 0; i < other.size(); i++)
        pList->add(other.get(i));
}

template <typename T>
List1D<T>::~List1D()
{
    // TODO
    delete pList;
}

template <typename T>
int List1D<T>::size() const
{
    // TODO
    return pList->size();
}

template <typename T>
T List1D<T>::get(int index) const
{
    // TODO
    return pList->get(index);
}

template <typename T>
void List1D<T>::set(int index, T value)
{
    // TODO
    pList->get(index) = value;
}

template <typename T>
void List1D<T>::add(const T &value)
{
    // TODO
    pList->add(value);
}

template <typename T>
void List1D<T>::remove(int index)
{
    pList->removeAt(index);
}

template <typename T>
string List1D<T>::toString() const
{
    // TODO
    stringstream ss;
    ss << "[";
    for (int i = 0; i < pList->size(); i++)
    {
        ss << pList->get(i);
        if (i < pList->size() - 1)
            ss << ", ";
    }
    ss << "]";
    return ss.str();
}

template <typename T>
ostream &operator<<(ostream &os, const List1D<T> &list)
{
    // TODO
    os << list.toString();
    return os;
}

// -------------------- List2D Method Definitions --------------------
template <typename T>
List2D<T>::List2D()
{
    // TODO
    pMatrix = new XArrayList<IList<T> *>();
}

template <typename T>
List2D<T>::List2D(List1D<T> *array, int num_rows)
{
    // TODO
    pMatrix = new XArrayList<IList<T> *>();
    for (int i = 0; i < num_rows; i++)
    {
        DLinkedList<T> *row = new DLinkedList<T>();
        for (int j = 0; j < array[i].size(); j++)
            row->add(array[i].get(j));
        pMatrix->add(row);
    }
}

template <typename T>
List2D<T>::List2D(const List2D<T> &other)
{
    // TODO
    pMatrix = new XArrayList<IList<T> *>();
    for (int i = 0; i < other.rows(); i++)
    {
        List1D<T> srcRow = other.getRow(i);
        DLinkedList<T> *newRow = new DLinkedList<T>();
        for (int j = 0; j < srcRow.size(); j++)
            newRow->add(srcRow.get(j));
        pMatrix->add(newRow);
    }
}

template <typename T>
List2D<T>::~List2D()
{
    // TODO
    for (int i = 0; i < pMatrix->size(); i++)
        delete pMatrix->get(i);
    delete pMatrix;
}

template <typename T>
int List2D<T>::rows() const
{
    // TODO
    return pMatrix->size();
}

template <typename T>
void List2D<T>::addRow(const List1D<T> &row)
{
    DLinkedList<T> *newRow = new DLinkedList<T>();
    for (int j = 0; j < row.size(); j++)
        newRow->add(row.get(j));
    pMatrix->add(newRow);
}

template <typename T>
void List2D<T>::removeRow(int index)
{
    delete pMatrix->removeAt(index);
}

template <typename T>
void List2D<T>::setRow(int rowIndex, const List1D<T> &row)
{
    // TODO
    delete pMatrix->get(rowIndex);
    DLinkedList<T> *newRow = new DLinkedList<T>();
    for (int j = 0; j < row.size(); j++)
        newRow->add(row.get(j));
    pMatrix->get(rowIndex) = newRow;
}

template <typename T>
T List2D<T>::get(int rowIndex, int colIndex) const
{
    // TODO
    return pMatrix->get(rowIndex)->get(colIndex);
}

template <typename T>
List1D<T> List2D<T>::getRow(int rowIndex) const
{
    // TODO
    IList<T> *row = pMatrix->get(rowIndex);
    List1D<T> result;
    for (int j = 0; j < row->size(); j++)
        result.add(row->get(j));
    return result;
}

template <typename T>
string List2D<T>::toString() const
{
    // TODO
    stringstream ss;
    ss << "[";
    for (int i = 0; i < pMatrix->size(); i++)
    {
        ss << "[";
        IList<T> *row = pMatrix->get(i);
        for (int j = 0; j < row->size(); j++)
        {
            ss << row->get(j);
            if (j < row->size() - 1)
                ss << ", ";
        }
        ss << "]";
        if (i < pMatrix->size() - 1)
            ss << ", ";
    }
    ss << "]";
    return ss.str();
}

template <typename T>
ostream &operator<<(ostream &os, const List2D<T> &matrix)
{
    // TODO
    os << matrix.toString();
    return os;
}

// -------------------- InventoryManager Method Definitions --------------------
inline InventoryManager::InventoryManager()
{
    // TODO
}

inline InventoryManager::InventoryManager(const List2D<InventoryAttribute> &matrix,
                                          const List1D<string> &names,
                                          const List1D<int> &quantities)
{
    // TODO
    for (int i = 0; i < names.size(); i++)
        addProduct(matrix.getRow(i), names.get(i), quantities.get(i));
}

inline InventoryManager::InventoryManager(const InventoryManager &other)
{
    // TODO
    for (int i = 0; i < other.size(); i++)
        addProduct(other.getProductAttributes(i), other.getProductName(i), other.getProductQuantity(i));
}

inline int InventoryManager::size() const
{
    // TODO
    return productNames.size();
}

inline List1D<InventoryAttribute> InventoryManager::getProductAttributes(int index) const
{
    // TODO
    return attributesMatrix.getRow(index);
}

inline string InventoryManager::getProductName(int index) const
{
    // TODO
    return productNames.get(index);
}

inline int InventoryManager::getProductQuantity(int index) const
{
    // TODO
    return quantities.get(index);
}

inline void InventoryManager::updateQuantity(int index, int newQuantity)
{
    // TODO
    quantities.set(index, newQuantity);
}

inline void InventoryManager::addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity)
{
    // TODO
    attributesMatrix.addRow(attributes);
    productNames.add(name);
    quantities.add(quantity);
}

inline void InventoryManager::removeProduct(int index)
{
    // TODO
    attributesMatrix.removeRow(index);
    productNames.remove(index);
    quantities.remove(index);
}

inline List1D<string> InventoryManager::query(string attributeName, const double &minValue,
                                              const double &maxValue, int minQuantity, bool ascending) const
{
    // TODO
    vector<pair<string, double>> matches;
    for (int i = 0; i < size(); i++)
    {
        if (quantities.get(i) < minQuantity)
            continue;
        List1D<InventoryAttribute> attrs = attributesMatrix.getRow(i);
        for (int j = 0; j < attrs.size(); j++)
        {
            InventoryAttribute attr = attrs.get(j);
            if (attr.name == attributeName && attr.value >= minValue && attr.value <= maxValue)
            {
                matches.push_back({productNames.get(i), attr.value});
                break;
            }
        }
    }
    sort(matches.begin(), matches.end(),
         [ascending](const pair<string, double> &a, const pair<string, double> &b)
         {
             return ascending ? a.second < b.second : a.second > b.second;
         });
    List1D<string> result;
    for (auto &p : matches)
        result.add(p.first);
    return result;
}

inline void InventoryManager::removeDuplicates()
{
    // TODO
    for (int i = size() - 1; i >= 0; i--)
    {
        string name = productNames.get(i);
        for (int j = 0; j < i; j++)
        {
            if (productNames.get(j) == name)
            {
                removeProduct(i);
                break;
            }
        }
    }
}

inline InventoryManager InventoryManager::merge(const InventoryManager &inv1,
                                                const InventoryManager &inv2)
{
    // TODO
    InventoryManager result;
    for (int i = 0; i < inv1.size(); i++)
        result.addProduct(inv1.getProductAttributes(i), inv1.getProductName(i), inv1.getProductQuantity(i));
    for (int i = 0; i < inv2.size(); i++)
        result.addProduct(inv2.getProductAttributes(i), inv2.getProductName(i), inv2.getProductQuantity(i));
    return result;
}

inline void InventoryManager::split(InventoryManager &section1,
                                    InventoryManager &section2,
                                    double ratio) const
{
    // TODO
    int total = size();
    int n1 = (int)(ratio * total);
    for (int i = 0; i < total; i++)
    {
        List1D<InventoryAttribute> attrs = attributesMatrix.getRow(i);
        string name = productNames.get(i);
        int qty = quantities.get(i);
        if (i < n1)
            section1.addProduct(attrs, name, qty);
        else
            section2.addProduct(attrs, name, qty);
    }
}

inline List2D<InventoryAttribute> InventoryManager::getAttributesMatrix() const
{
    // TODO
    return attributesMatrix;
}

inline List1D<string> InventoryManager::getProductNames() const
{
    // TODO
    return productNames;
}

inline List1D<int> InventoryManager::getQuantities() const
{
    // TODO
    return quantities;
}

inline string InventoryManager::toString() const
{
    // TODO
    stringstream ss;
    ss << "InventoryManager[\n";
    for (int i = 0; i < size(); i++)
    {
        ss << "  " << i << ": " << productNames.get(i)
           << ", Qty: " << quantities.get(i)
           << ", Attrs: [";
        List1D<InventoryAttribute> attrs = attributesMatrix.getRow(i);
        for (int j = 0; j < attrs.size(); j++)
        {
            ss << attrs.get(j).toString();
            if (j < attrs.size() - 1)
                ss << ", ";
        }
        ss << "]\n";
    }
    ss << "]";
    return ss.str();
}

#endif /* INVENTORY_MANAGER_H */
