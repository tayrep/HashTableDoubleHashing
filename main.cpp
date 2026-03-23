#include <iostream>
#include <vector>

template <typename V>
class HashTable {
    static const size_t defaultCapacity = 8;
    static const double rehashSize = 0.75;

    struct Node {
        V value;
        bool deleted;
        bool visited;

        Node() : deleted(false), visited(false);
    };

    std::vector<Node> table;
    size_t size;
    size_t capacity;

    size_t hash1(const V& _value) const {
        size_t h = std::hash<T>(_value);
        return h % capacity;
    }

    size_t hash2(const V& _value) const {
        size_t h = std::hash<T>(_value);
        return (h % (capacity - 1)) + 1;
    }

    void rehash() {
        std::vector<Node> oldTable = std::move(table);
        capacity *= 2;
        table.resize(capacity);
        for (auto& node : table) {
            node = Node();
        }
        size = 0;

        for (const auto& node : oldTable) {
            if (node.visited && !node.deleted)
                add();
        }
    }

public:
    HashTable(size_t initCapacity) : table(initCapacity), size(0), capacity(initCapacity);

    void add(const V& _value) {
        if (size >= capacity / 2)
            rehash();

        size_t i = hash1(_value);
        size_t s = hash2(_value);

        while (table[i].visited) {
            if (!table[i].deleted) {
                table[i].value = _value;
                return;
            }
            i = (i + s) % capacity;
        }

        table[i].value = _value;
        table[i].visited = true;
        table[i].deleted = false;
        size++;
    }

    bool remove(const V& _value) {
        size_t i = hash1(_value);
        size_t s = hash2(_value);

        while (table[i].visited) {
            if (!table[i].deleted) {
                table[i].deleted = true;
                size--;
                return true;
            }
            i = (i + s) % capacity;
        }

        return false;
    }

    V* find(const V& _value) {
        size_t i = hash1(_value);
        size_t s = hash2(_value);

        while (table[i].visited) {
            if (!table[i].deleted) {
                return &table[i].value;
            }
            i = (i + s) % capacity;
        }
        return nullptr;
    }
};

int main()
{
    HashTable<int> table;

    table.add(50);
    table.add(50);
    table.add(30);
    table.add(20);

    std::cout << table.find(50) << std::endl;

}
