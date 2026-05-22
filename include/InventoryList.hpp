#ifndef INVENTORY_LIST_HPP
#define INVENTORY_LIST_HPP

#include <string>

enum class ItemType {
    HEALTH_POTION,
    ELIXIR_OF_STRENGTH
};

struct InventoryNode {
    ItemType type;
    std::string name;
    InventoryNode* next;

    InventoryNode(ItemType t, const std::string& n) : type(t), name(n), next(nullptr) {}
};

class InventoryList {
private:
    InventoryNode* head;
    int count;

public:
    InventoryList() : head(nullptr), count(0) {}

    // Destructor to clean up allocated nodes
    ~InventoryList() {
        clear();
    }

    // Disable copy constructor and assignment operator to avoid double-free errors
    InventoryList(const InventoryList&) = delete;
    InventoryList& operator=(const InventoryList&) = delete;

    // Add item to the end of the linked list
    void push_back(ItemType type, const std::string& name) {
        InventoryNode* newNode = new InventoryNode(type, name);
        if (!head) {
            head = newNode;
        } else {
            InventoryNode* temp = head;
            while (temp->next) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        count++;
    }

    // Remove first occurrence of a specific item type (consuming it)
    bool remove(ItemType type) {
        if (!head) return false;

        if (head->type == type) {
            InventoryNode* temp = head;
            head = head->next;
            delete temp;
            count--;
            return true;
        }

        InventoryNode* curr = head;
        while (curr->next && curr->next->type != type) {
            curr = curr->next;
        }

        if (curr->next) {
            InventoryNode* temp = curr->next;
            curr->next = curr->next->next;
            delete temp;
            count--;
            return true;
        }

        return false;
    }

    // Count items of a specific type (e.g., number of Health Potions)
    int getItemCount(ItemType type) const {
        int itemNum = 0;
        InventoryNode* temp = head;
        while (temp) {
            if (temp->type == type) {
                itemNum++;
            }
            temp = temp->next;
        }
        return itemNum;
    }

    // Check if the inventory is empty
    bool isEmpty() const {
        return head == nullptr;
    }

    // Clear the inventory (free all nodes)
    void clear() {
        while (head) {
            InventoryNode* temp = head;
            head = head->next;
            delete temp;
        }
        count = 0;
    }

    // Get number of total items in the inventory
    int size() const {
        return count;
    }

    // Expose head for custom UI rendering and traversal
    const InventoryNode* getHead() const {
        return head;
    }
};

#endif // INVENTORY_LIST_HPP
