#include <iostream>
#include <string>

class Processor {
public:
    virtual int process(int value) const = 0;
    virtual std::string name() const = 0;
    virtual ~Processor() = default;
};

class AddProcessor : public Processor {
    int delta;
public:
    AddProcessor(int d) : delta(d) {}

    int process(int value) const override {
        return value + delta;
    }

    std::string name() const override {
        return "Add";
    }
};

class MulProcessor : public Processor {
    int factor;
public:
    MulProcessor(int f) : factor(f) {}

    int process(int value) const override {
        return value * factor;
    }

    std::string name() const override {
        return "Mul";
    }
};

struct Node {
    int value;
    Node* next;

    Node(int v, Node* n = nullptr) : value(v), next(n) {}
};

class IntList {
    Node* head;

public:
    IntList() : head(nullptr) {}

    ~IntList() {
        clear();
    }

    void push_front(int value) {
        head = new Node(value, head);
    }

    void apply(const Processor& p) {
        Node* current = head;
        while (current) {
            current->value = p.process(current->value);
            current = current->next;
        }
    }

    int sum_greater_than(int limit) const {
        int sum = 0;
        Node* current = head;
        while (current) {
            if (current->value > limit) {
                sum += current->value;
            }
            current = current->next;
        }
        return sum;
    }

    void print() const {
        Node* current = head;
        while (current) {
            std::cout << current->value << " ";
            current = current->next;
        }
        std::cout << std::endl;
    }

    void clear() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main() {
    IntList numbers;
    numbers.push_front(3);
    numbers.push_front(1);
    numbers.push_front(4);

    std::cout << "Start: ";
    numbers.print();

    AddProcessor add2(2);
    MulProcessor mul3(3);

    numbers.apply(add2);
    std::cout << add2.name() << ": ";
    numbers.print();

    numbers.apply(mul3);
    std::cout << mul3.name() << ": ";
    numbers.print();

    std::cout << "Sum = " << numbers.sum_greater_than(10) << std::endl;

    return 0;
}