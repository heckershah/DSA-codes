#include <iostream>
using namespace std;

class Node
{
private:
    int element;
    Node* next_node;
public:
    Node(int i = 0, Node* n = nullptr);

    int retrieve() const;
    Node* next() const;
    void setnext(Node* n);
    void setelement(int);
};
Node::Node(int i, Node* n) : element(i), next_node(n){} // empty constructor 
int Node::retrieve() const
{
    return element;
}
Node* Node::next() const
{
    return next_node;
}
void Node::setelement(int i)
{
    element = i;
}
void Node::setnext(Node* n)
{
    next_node = n;
}


class Sll  // single linked list
{
private:
    Node* list_head;
public:
    Sll()
    {
        list_head = nullptr;
    }
    bool empty() const;
    Node* head() const;
    int front() const;
    void display() const;
    int size() const;
    int count(int) const;
    int end() const;
    void push_front(int);
    int pop_front();
    void push_end(int);
    void pop_end();
    int erase(int);
};

bool Sll::empty() const
{
    return list_head == nullptr;
}
Node* Sll::head() const
{
    return list_head;
}
int Sll::front() const
{
    if (empty())
        throw "Underflow";
    return head()->retrieve();
}
int Sll::size() const
{
    int node_count = 0;
    for (Node* ptr = head(); ptr != nullptr; ptr = ptr->next())
    {
        node_count++;
    }
    return node_count;
}
int Sll::count(int n) const
{
    int count = 0;
    for (Node* ptr = head(); ptr != nullptr; ptr = ptr->next())
    {
        if (ptr->retrieve() == n)
            count++;
    }
    return count;
}
void Sll::display() const
{
    if (empty())
        throw "UNDERFLOW";
    for (Node* ptr = head(); ptr != nullptr; ptr = ptr->next())
    {
        cout << ptr->retrieve() << "\t";
    }
    cout << endl;
}
int Sll::end() const
{
    if (empty())
        throw "Underflow";
    Node* ptr; // declaring this before the loop to be able to access it after the loop ends
    for (ptr = head(); ptr->next() != nullptr; ptr = ptr->next()) //till ptr next becomes null 
        //if retrieving ptr value it would give error if its pointing to null
    {   }
    return ptr->retrieve();
}
void Sll::push_front(int n)
{
    list_head = new Node(n, head());
}
void Sll::push_end(int n)
{
    if (empty())
    {
        push_front(n);
        return;
    }
    Node* ptr;
    for (ptr = head(); ptr->next() != nullptr; ptr = ptr->next())
    {
    }
    ptr->setnext(new Node(n, nullptr));
}
int Sll::pop_front()
{
    if (empty())
    {
        throw "Underflow";
    }
    int e = front();
    Node* ptr = head();
    list_head = list_head->next();
    delete ptr;
    ptr = nullptr;
    return e;
}
void Sll::pop_end()
{
    if (empty())
    {
        throw "Underflow";
    }
    if (head()->next() == nullptr)
    {
        pop_front();
        return;
    }
    Node* ptr;
    for (ptr = head(); ptr->next()->next() != nullptr; ptr = ptr->next())
    {
    }
    delete ptr->next();
    ptr->setnext(nullptr);
}
int Sll::erase(int n)
{
    if (empty())
        throw "Underflow";
    int node_count = 0;
    while (!empty() && head()->retrieve() == n) // while loop for iterating over the head till the value is removed
    {
        pop_front();
        node_count++;
    }
    Node* prev = head(); // for removing value from the rest of nodes
    Node* ptr;
    if (prev != nullptr) {
        ptr = prev->next();
    }
    else {
        ptr = nullptr;
    }
    //Node* ptr = (prev != nullptr) ? prev->next() : nullptr
    while (ptr != nullptr)
    {
        if (ptr->retrieve() == n)
        {
            prev->setnext(ptr->next());
            delete ptr;
            ptr = prev->next();
            node_count++;
        }
        else
        {
            prev = ptr;
            ptr = ptr->next();
        }
    }
    return node_count;
}
int main()
{
    Sll l;
    l.push_front(7);
    l.push_front(9);
    l.push_front(3);
    l.push_front(1);
    l.push_front(1);
    l.push_end(6);
    l.display();
  //  l.pop_front();
  //  l.display();
  //  l.pop_end();
  //  l.display();
    l.erase(1);
    l.display();
    l.erase(9);
    l.display();
}