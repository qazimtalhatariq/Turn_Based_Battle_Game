#ifndef ACTION_STACK_HPP
#define ACTION_STACK_HPP

#include <string>

struct StackNode {
    std::string text;
    StackNode* next;

    StackNode(const std::string& t, StackNode* n = nullptr) : text(t), next(n) {}
};

class ActionStack {
private:
    StackNode* topNode;
    int count;

public:
    ActionStack() : topNode(nullptr), count(0) {}

    // Destructor to clean up stack memory
    ~ActionStack() {
        clear();
    }

    // Disable copy constructor and assignment to prevent double-free
    ActionStack(const ActionStack&) = delete;
    ActionStack& operator=(const ActionStack&) = delete;

    // Push action onto the stack (adds to the top, LIFO)
    void push(const std::string& actionText) {
        StackNode* newNode = new StackNode(actionText, topNode);
        topNode = newNode;
        count++;
    }

    // Pop the latest action off the stack
    bool pop() {
        if (isEmpty()) return false;
        StackNode* temp = topNode;
        topNode = topNode->next;
        delete temp;
        count--;
        return true;
    }

    // Get the latest action text
    std::string top() const {
        if (isEmpty()) return "";
        return topNode->text;
    }

    // Check if the stack is empty
    bool isEmpty() const {
        return topNode == nullptr;
    }

    // Get the total number of actions logged
    int size() const {
        return count;
    }

    // Clear the stack history
    void clear() {
        while (topNode) {
            StackNode* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
        count = 0;
    }

    // Expose the top node for custom traversal (newest to oldest) in UI
    const StackNode* getTopNode() const {
        return topNode;
    }
};

#endif // ACTION_STACK_HPP
