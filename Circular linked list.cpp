#include <iostream>
using namespace std;

class Node
{
private:
    int element;
    Node* next_ptr;

public:
    Node(int e = 0, Node* n = nullptr);
    int retrieve() const;
    Node* next() const;
    void setelement(int e);
    void setnext(Node* n);
};
Node::Node(int e, Node* n) : element(e), next_ptr(n) {}

int Node::retrieve() const
{
    return element;
}
Node* Node::next() const
{
    return next_ptr;
}
void Node::setelement(int e)
{
    element = e;
}
void Node::setnext(Node* n)
{
    next_ptr = n;
}

class Cll
{
private:
    Node* tail;

public:
    Cll();
    bool empty() const;
    Node* head() const;
    void display() const;
    void push_front(int n);
    void push_end(int n);
    int pop_front();
    int pop_end();
    int erase(int n);
};

Cll::Cll() : tail(nullptr) {}

bool Cll::empty() const
{
    return tail == nullptr;
}

Node* Cll::head() const
{
    if (empty()) return nullptr;
    return tail->next();
}

void Cll::display() const
{
    if (empty())
        throw "Underflow";
    Node* ptr = head();
    do
    {
        cout << ptr->retrieve() << "\t";
        ptr = ptr->next();
    }while (ptr != head());
    cout << endl;
}

void Cll::push_front(int n)
{
    Node* new_node = new Node(n);
    if (empty()) 
    {
        tail = new_node;
        tail->setnext(tail);
    }
    else
    {
        new_node->setnext(head());
        tail->setnext(new_node);
    }
}

void Cll::push_end(int n)
{
    push_front(n);
    tail = tail->next();
}

int Cll::pop_front()
{
    if (empty()) 
        throw "Underflow";
    Node* h = head();
    int val = h->retrieve();
    if (tail == h)
    {
        delete h;
        tail = nullptr;
    }
    else
    {
        tail->setnext(h->next());
        delete h;
    }
    return val;
}
int Cll::pop_end()
{
    if (empty()) throw "Underflow";

    Node* h = head();

    if (h == tail)
        return pop_front();

    Node* ptr = h;
    while (ptr->next() != tail)
        ptr = ptr->next();

    int val = tail->retrieve();
    delete tail;
    tail = ptr;
    tail->setnext(head());

    return val;
}

int Cll::erase(int n)
{
    if (empty())
        throw "Underflow";

    int count = 0;
    Node* h = head();
    Node* ptr = h;
    Node* prev = tail;

    do {
        if (ptr->retrieve() == n)
        {

            if (ptr == tail && ptr == head())
            {
                delete ptr;
                tail = nullptr;
                return 1;
            }
            if (ptr == head())
            {
                tail->setnext(ptr->next());
                delete ptr;
                ptr = tail->next();
                count++;
                continue;
            }
            if (ptr == tail) 
            {
                prev->setnext(head());
                delete ptr;
                tail = prev;
                count++;
                break;
            }
            prev->setnext(ptr->next());
            delete ptr;
            ptr = prev->next();
            count++;
            continue;
        }
        prev = ptr;
        ptr = ptr->next();

    } while (ptr != head());
    return count;
}

int main() {
    Cll l;
    l.push_front(5);
    l.push_front(3);
    l.push_end(7);
    l.push_end(9);
    l.display();

    l.pop_front();
    l.display();
    l.erase(7);
    l.display();
}
