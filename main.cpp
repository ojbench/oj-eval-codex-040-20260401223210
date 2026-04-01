#include <iostream>
#include <memory>
#include <optional>
#include <string>

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T value;
        std::shared_ptr<Node> next;
        std::weak_ptr<Node> prev;

        Node(const T& val) : value(val), next(nullptr) {}
    };

    std::shared_ptr<Node> head;
    std::weak_ptr<Node> tail;
    size_t length;

public:
    class iterator {
    private:
        std::shared_ptr<Node> current;

    public:
        explicit iterator(std::shared_ptr<Node> node) : current(std::move(node)) {}

        T& operator*() {
            return current->value;
        }

        iterator operator++(int) {
            iterator tmp = *this;
            if (current) current = current->next;
            return tmp;
        }

        bool operator==(const iterator& other) const {
            return current.get() == other.current.get();
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }
    };

    DoublyLinkedList() : head(nullptr), length(0) {}

    bool empty() const { return length == 0; }
    size_t size() const { return length; }

    void push_front(const T& value) {
        auto node = std::make_shared<Node>(value);
        node->next = head;
        if (head) {
            head->prev = node;
        } else {
            tail = node;
        }
        head = node;
        ++length;
    }

    void push_back(const T& value) {
        auto node = std::make_shared<Node>(value);
        auto t = tail.lock();
        if (!t) {
            head = node;
            tail = node;
        } else {
            t->next = node;
            node->prev = t;
            tail = node;
        }
        ++length;
    }

    std::optional<T> pop_front() {
        if (!head) return std::nullopt;
        T val = head->value;
        auto next = head->next;
        if (next) {
            next->prev.reset();
            head = next;
        } else {
            head.reset();
            tail.reset();
        }
        --length;
        return val;
    }

    std::optional<T> pop_back() {
        if (empty()) return std::nullopt;
        auto t = tail.lock();
        T val = t->value;
        auto p = t->prev.lock();
        if (p) {
            p->next.reset();
            tail = p;
        } else {
            head.reset();
            tail.reset();
        }
        --length;
        return val;
    }

    iterator begin() { return iterator(head); }
    iterator end() { return iterator(nullptr); }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    DoublyLinkedList<long long> lst;
    std::string cmd;
    // Minimal CLI for sanity testing; not required by OJ but harmless
    while (std::cin >> cmd) {
        if (cmd == "push_front") {
            long long x; std::cin >> x; lst.push_front(x);
        } else if (cmd == "push_back") {
            long long x; std::cin >> x; lst.push_back(x);
        } else if (cmd == "pop_front") {
            auto v = lst.pop_front();
            if (v) std::cout << *v << "\n"; else std::cout << "None\n";
        } else if (cmd == "pop_back") {
            auto v = lst.pop_back();
            if (v) std::cout << *v << "\n"; else std::cout << "None\n";
        } else if (cmd == "size") {
            std::cout << lst.size() << "\n";
        } else if (cmd == "print") {
            bool first = true;
            for (auto it = lst.begin(); it != lst.end(); it++) {
                if (!first) std::cout << ' ';
                std::cout << *it;
                first = false;
            }
            std::cout << "\n";
        }
    }
    return 0;
}
