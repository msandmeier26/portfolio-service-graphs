#include "ds/stack.hpp"
#include <iostream>
#include <string>

int main() {
    Stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);
    s.push(15);
    
    std::cout << "size: " << s.size() << "\n";
    std::cout << "top: " << s.peek() << "\n";
    
    s.pop();
    std::cout << "top after pop: " << s.peek() << "\n";
    
    Stack<std::string> words{"hello", "world"};
    std::cout << "words top: " << words.peek() << "\n";
    
    return 0;
}