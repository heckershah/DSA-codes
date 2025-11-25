#include <iostream>
using namespace std;

class Node {
private:
    Node* next_ptr;
    Node* prev_ptr;
    int element;
public:
    Node(int e = 0, Node* next = nullptr, Node* prev = nullptr);
    int retrieve() const;
    Node* next() const;
    Node* prev() const;
    void setnext(Node* n);
    void setprev(Node* p);
    void setelement(int e);
};
Node::Node(int e, Node* n, Node* p) : element(e), next_ptr(n), prev_ptr(p) {}
int Node::retrieve() const
{
    return element;
}
Node* Node::next() const
{
    return next_ptr;
}
Node* Node::prev() const
{
    return prev_ptr;
}
void Node::setnext(Node* n)
{
    next_ptr = n;
}
void Node::setprev(Node* p)
{
    prev_ptr = p;
}
void Node::setelement(int e)
{
    element = e;
}

class Dll
{
private:
    Node* list_head;
    Node* list_tail;
public:
    Dll();
    Node* head() const;
    Node* tail() const;
    int front() const;
    int end() const;
    void display() const;
    int size() const;
    int count(int n) const;
    void push_front(int n);
    int pop_front();
    void push_end(int n);
    int pop_end();
    void erase(int n);
    bool empty() const;
};
Dll::Dll() : list_head(nullptr), list_tail(nullptr) {}
Node* Dll::head() const 
{
    return list_head;
}
Node* Dll::tail() const
{
    return list_tail;
}
bool Dll::empty() const
{
    return list_head == nullptr;
}
int Dll::front() const
{
    if (empty())
        throw "underflow";
    
    return list_head->retrieve();
}
int Dll::end() const
{
    if (empty())
        throw "underflow";

    return list_tail->retrieve();
}

void Dll::display() const
{
    if (empty()) 
        throw "Undeflow";

    for (Node* ptr = list_head; ptr != nullptr; ptr = ptr->next())
    {
        cout << ptr->retrieve() << "\t";
    }
    cout << endl;
}
int Dll::size() const
{
    int count = 0;
    for (Node* ptr = list_head; ptr != nullptr; ptr = ptr->next())
    {
        count++;
    }
    return count;
}
int Dll::count(int n) const
{
    int count = 0;
    for (Node* ptr = list_head; ptr != nullptr; ptr = ptr->next())
    {
        if (ptr->retrieve() == n) {
            count++;
        }
    }
    return count;
}
void Dll::push_front(int n) {
    Node* new_node = new Node(n, list_head, nullptr);
    if (empty())
    {
        list_head = list_tail = new_node;
    }
    else
    {
        list_head->setprev(new_node);
        list_head = new_node;
    }
}
void Dll::push_end(int n) {
    Node* new_node = new Node(n, nullptr, list_tail);

    if (tail() == nullptr)
    {
        list_head = list_tail = new_node;
    }
    else
    {
        list_tail->setnext(new_node);
        list_tail = new_node;
    }
}
int Dll::pop_front() {
    if (empty())
    {
        throw "underflow";
    }
    int value = list_head->retrieve();
    Node* temp = list_head;
    if (list_head == list_tail)
    {
        list_head = list_tail = nullptr;
    }
    else
    {
        list_head = list_head->next();
        list_head->setprev(nullptr);
    }
    delete temp;
    return value;
}
int Dll::pop_end() {
    if (list_tail == nullptr)
    {
        throw "underflow";
    }
    int value = list_tail->retrieve();
    Node* temp = list_tail;

    if (list_head == list_tail) 
    {
        list_head = list_tail = nullptr;
    }
    else
    {
        list_tail = list_tail->prev();
        list_tail->setnext(nullptr);
    }
    delete temp;
    return value;
}
void Dll::erase(int n) {
    if (empty())
        throw "Underflow";

    Node* current = list_head;
    while (current != nullptr) {
        if (current->retrieve() == n)
        {
            Node* temp = current;
            // Update previous node's next pointer
            if (current->prev() != nullptr) {
                current->prev()->setnext(current->next());
            }
            else
            {
                list_head = current->next();
            }
            if (current->next() != nullptr) {
                current->next()->setprev(current->prev());
            }
            else 
            {
                list_tail = current->prev();
            }
            current = current->next();
            delete temp;
        }
        else
        {
            current = current->next();
        }
    }
}

int main() {
    Dll l;
    l.push_front(9);
    l.push_front(10);
    l.push_front(10);
    l.push_front(11);
    l.display();
    l.push_end(12);
    l.display();
    l.erase(10);
    l.display();

}