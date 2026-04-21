#ifndef INVENTORY_COMPRESSOR_H
#define INVENTORY_COMPRESSOR_H

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <utility>
#include <functional>
#include "app/inventory.h"
#include "hash/xMap.h"
#include "heap/Heap.h"
#include "list/XArrayList.h"

// Hash function for char keys used internally
static int charKeyHash(char &key, int cap)
{
    return ((unsigned char)key) % cap;
}

// operator<< for pair<char,int> required by XArrayList<pair<char,int>>::toString
inline std::ostream &operator<<(std::ostream &os, const std::pair<char, int> &p)
{
    return os << "(" << p.first << ":" << p.second << ")";
}

template <int treeOrder>
class HuffmanTree
{
public:
    struct HuffmanNode
    {
        char symbol;
        int freq;
        XArrayList<HuffmanNode *> children;

        HuffmanNode(char s, int f) : symbol(s), freq(f) {}
        HuffmanNode(int f, const XArrayList<HuffmanNode *> &childs)
            : symbol('\0'), freq(f), children(childs) {}
    };

    HuffmanTree();
    ~HuffmanTree();

    void build(XArrayList<pair<char, int>> &symbolsFreqs);
    void generateCodes(xMap<char, std::string> &table);
    std::string decode(const std::string &huffmanCode);

private:
    HuffmanNode *root;

    static int nodeCompare(HuffmanNode *&a, HuffmanNode *&b)
    {
        if (a->freq < b->freq) return -1;
        if (a->freq > b->freq) return 1;
        return 0;
    }

    void deleteNode(HuffmanNode *node)
    {
        if (!node) return;
        for (int i = 0; i < node->children.size(); i++)
            deleteNode(node->children.get(i));
        delete node;
    }
};

template <int treeOrder>
class InventoryCompressor
{
public:
    InventoryCompressor(InventoryManager *manager);
    ~InventoryCompressor();

    void buildHuffman();
    void printHuffmanTable();
    std::string productToString(const List1D<InventoryAttribute> &attributes, const std::string &name);
    std::string encodeHuffman(const List1D<InventoryAttribute> &attributes, const std::string &name);
    std::string decodeHuffman(const std::string &huffmanCode, List1D<InventoryAttribute> &attributesOutput, std::string &nameOutput);

private:
    xMap<char, std::string> *huffmanTable;
    InventoryManager *invManager;
    HuffmanTree<treeOrder> *tree;
};

#endif // INVENTORY_COMPRESSOR_H

//////////////////////////////////////////////////////////////////////
//                   HuffmanTree implementations
//////////////////////////////////////////////////////////////////////

template <int treeOrder>
HuffmanTree<treeOrder>::HuffmanTree() : root(nullptr) {}

template <int treeOrder>
HuffmanTree<treeOrder>::~HuffmanTree()
{
    deleteNode(root);
    root = nullptr;
}

template <int treeOrder>
void HuffmanTree<treeOrder>::build(XArrayList<pair<char, int>> &symbolsFreqs)
{
    if (root) { deleteNode(root); root = nullptr; }

    int n = symbolsFreqs.size();
    if (n == 0) return;

    Heap<HuffmanNode *> minHeap(&HuffmanTree<treeOrder>::nodeCompare);

    for (int i = 0; i < n; i++)
        minHeap.push(new HuffmanNode(symbolsFreqs.get(i).first,
                                     symbolsFreqs.get(i).second));

    while (minHeap.size() > 1)
    {
        XArrayList<HuffmanNode *> children;
        int totalFreq = 0;
        int take = (minHeap.size() < treeOrder) ? minHeap.size() : treeOrder;
        for (int i = 0; i < take; i++)
        {
            HuffmanNode *node = minHeap.pop();
            children.add(node);
            totalFreq += node->freq;
        }
        minHeap.push(new HuffmanNode(totalFreq, children));
    }

    root = minHeap.pop();
}

template <int treeOrder>
void HuffmanTree<treeOrder>::generateCodes(xMap<char, std::string> &table)
{
    if (!root) return;

    // Single-node tree: assign code "0"
    if (root->children.size() == 0)
    {
        table.put(root->symbol, "0");
        return;
    }

    std::function<void(HuffmanNode *, std::string)> dfs;
    dfs = [&](HuffmanNode *node, std::string code) {
        if (node->children.size() == 0)
        {
            if (node->symbol != '\0')
                table.put(node->symbol, code);
            return;
        }
        for (int i = 0; i < node->children.size(); i++)
            dfs(node->children.get(i), code + char('0' + i));
    };

    dfs(root, "");
}

template <int treeOrder>
std::string HuffmanTree<treeOrder>::decode(const std::string &huffmanCode)
{
    if (!root) return "";

    // Single-node tree: each digit decodes to root->symbol
    if (root->children.size() == 0)
        return std::string(huffmanCode.size(), root->symbol);

    std::string result;
    HuffmanNode *current = root;
    for (char c : huffmanCode)
    {
        int childIdx = c - '0';
        if (childIdx < 0 || childIdx >= current->children.size())
            break;
        current = current->children.get(childIdx);
        if (current->children.size() == 0)
        {
            if (current->symbol != '\0')
                result += current->symbol;
            current = root;
        }
    }
    return result;
}

//////////////////////////////////////////////////////////////////////
//                 InventoryCompressor implementations
//////////////////////////////////////////////////////////////////////

template <int treeOrder>
InventoryCompressor<treeOrder>::InventoryCompressor(InventoryManager *manager)
{
    this->invManager = manager;
    this->huffmanTable = new xMap<char, std::string>(&charKeyHash);
    this->tree = new HuffmanTree<treeOrder>();
}

template <int treeOrder>
InventoryCompressor<treeOrder>::~InventoryCompressor()
{
    delete huffmanTable;
    delete tree;
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::productToString(
    const List1D<InventoryAttribute> &attributes, const std::string &name)
{
    std::string result = name + "|";
    for (int i = 0; i < attributes.size(); i++)
    {
        result += attributes.get(i).toString();
        if (i < attributes.size() - 1) result += ",";
    }
    return result;
}

template <int treeOrder>
void InventoryCompressor<treeOrder>::buildHuffman()
{
    // Count character frequencies across all product strings
    xMap<char, int> freqMap(&charKeyHash);
    for (int i = 0; i < invManager->size(); i++)
    {
        std::string s = productToString(
            invManager->getProductAttributes(i),
            invManager->getProductName(i));
        for (char c : s)
        {
            if (freqMap.containsKey(c))
                freqMap.get(c)++;
            else
                freqMap.put(c, 1);
        }
    }

    XArrayList<pair<char, int>> symbolsFreqs;
    DLinkedList<char> keyList = freqMap.keys();
    for (char k : keyList)
        symbolsFreqs.add(std::make_pair(k, freqMap.get(k)));

    tree->build(symbolsFreqs);
    tree->generateCodes(*huffmanTable);
}

template <int treeOrder>
void InventoryCompressor<treeOrder>::printHuffmanTable()
{
    DLinkedList<char> keys = huffmanTable->keys();
    for (char ch : keys)
        std::cout << "'" << ch << "' : " << huffmanTable->get(ch) << std::endl;
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::encodeHuffman(
    const List1D<InventoryAttribute> &attributes, const std::string &name)
{
    std::string text = productToString(attributes, name);
    std::string encoded;
    for (char c : text)
        encoded += huffmanTable->get(c);
    return encoded;
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::decodeHuffman(
    const std::string &huffmanCode,
    List1D<InventoryAttribute> &attributesOutput,
    std::string &nameOutput)
{
    std::string decoded = tree->decode(huffmanCode);

    // Format: "name|attr1name: value,attr2name: value,..."
    size_t sep = decoded.find('|');
    if (sep == std::string::npos)
    {
        nameOutput = decoded;
        return decoded;
    }

    nameOutput = decoded.substr(0, sep);
    std::string attrsPart = decoded.substr(sep + 1);

    std::stringstream ss(attrsPart);
    std::string attrStr;
    while (std::getline(ss, attrStr, ','))
    {
        size_t colonPos = attrStr.find(": ");
        if (colonPos != std::string::npos)
        {
            std::string attrName = attrStr.substr(0, colonPos);
            double attrValue = std::stod(attrStr.substr(colonPos + 2));
            attributesOutput.add(InventoryAttribute(attrName, attrValue));
        }
    }

    return decoded;
}
