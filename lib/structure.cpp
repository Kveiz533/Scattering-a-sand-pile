#include "structure.h"

void Stack::push(uint64_t color, int16_t coordinate_x, int16_t coordinate_y) {
    Node* newNode = new Node();
    newNode->color = color;
    newNode->coordinate_x = coordinate_x;
    newNode->coordinate_y = coordinate_y;
    newNode->next = head;
    head = newNode;
};

void Stack::pop() {
    if (head != NULL) {
        Node* temp = head; 
        head = head->next; 
        delete temp; 
    }
};

void Stack::del() {
    while (head != 0) {
        pop();
    }
};

