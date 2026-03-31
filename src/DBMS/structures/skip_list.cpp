#include <iostream>
using namespace std;

struct Node {
    int LEVEL;
    int VALUE;
    Node** NEXT_AT; // NEXT_AT[i] = nodo siguiente del level [i]

    int randomLevel(int max_level){
        int level = 0;
        for (int i = 0; i <= max_level; i++) level += rand() % 2;
        return level;
    };
   
    Node(int max_level=0, int value=0, bool sentinel = false){
        if (sentinel) this->LEVEL = max_level;
        else this->LEVEL = randomLevel(max_level);
        this->VALUE = value;
        this->NEXT_AT = new Node*[LEVEL + 1];
        for (int i = 0; i <= LEVEL; i++) this->NEXT_AT[i] = nullptr;
    }
    
    ~Node(){
        for (int i = 0; i <= LEVEL; i++){
            this->NEXT_AT[i] = nullptr;
            delete this->NEXT_AT[i];
        }
        delete[] this->NEXT_AT;
    };
};

class SkipList{
private:
    int MAX_LEVEL; // 0 = nivel raiz
    Node* SENTINEL;
    Node* NIL;

public:
    SkipList(int max_level = 0){
        this->MAX_LEVEL = max_level;
        this->SENTINEL = new Node(MAX_LEVEL, -2e9, true);
        this->NIL = new Node(MAX_LEVEL, 2e9, true);
        for (int i = MAX_LEVEL; i >= 0; i--) SENTINEL->NEXT_AT[i] = NIL;
    };

    void insert(int value){
        Node* new_node = new Node(MAX_LEVEL, value);
        Node* curr_node = SENTINEL;
        int curr_level = new_node->LEVEL;
        while ( curr_level >= 0 ) {
            if (
                curr_node->NEXT_AT[curr_level] == nullptr ||
                curr_node->NEXT_AT[curr_level]->VALUE > new_node->VALUE
            ){
                Node* temp = curr_node->NEXT_AT[curr_level];
                curr_node->NEXT_AT[curr_level] = new_node;
                new_node->NEXT_AT[curr_level] = temp;
                curr_level--;
            }
            else curr_node = curr_node->NEXT_AT[curr_level];
        };
    };

    bool search(int value){
        int curr_level = MAX_LEVEL;
        Node* curr_node = SENTINEL;
        while ( curr_level >= 0 ){
            if (curr_node->VALUE == value) return true;
            else if (
                curr_node->NEXT_AT[curr_level] == nullptr ||
                curr_node->NEXT_AT[curr_level]->VALUE > value
            ){
                curr_level--;
            }
            else curr_node = curr_node->NEXT_AT[curr_level];
        }
        return false;
    };

    void remove(int value){
        int curr_level = MAX_LEVEL;
        Node* curr_node = SENTINEL;
        Node* prev_node = curr_node;
        while ( curr_level >= 0 ){
            if (curr_node->VALUE == value){
                for (int i = curr_node->LEVEL; i >= 0; i--){
                    prev_node->NEXT_AT[i] = prev_node->NEXT_AT[i]->NEXT_AT[i];
                }
                delete curr_node;
                break;
            }
            else if (
                curr_node->NEXT_AT[curr_level] == nullptr ||
                curr_node->NEXT_AT[curr_level]->VALUE > value
            ){
                curr_level--;
            }
            else{
                prev_node = curr_node;
                curr_node = curr_node->NEXT_AT[curr_level];
            };
        }
    };

    void print(){
        Node* curr_node;
        for (int i = MAX_LEVEL; i >= 0; i--){
            curr_node = SENTINEL->NEXT_AT[i];
            cout << "Piso [" << i << "]: SENTINEL -> ";
            while(curr_node->NEXT_AT[i] != nullptr){
                cout << curr_node->VALUE << " -> ";
                curr_node = curr_node->NEXT_AT[i];
            }
            cout << "NIL" << endl;
        }
        cout << endl;   
    };

    ~SkipList(){
        Node* curr_node = SENTINEL;
        while(curr_node->NEXT_AT[0] != nullptr){
            Node* delete_node = curr_node;
            curr_node = curr_node->NEXT_AT[0];
            delete delete_node;
        }
        delete curr_node;
    };
};

// TODO: Volver class template el skip_list
int main()
{
    srand(time(NULL));
    SkipList skip_list(10);
    skip_list.print();
    skip_list.insert(1);
    skip_list.insert(2);
    skip_list.insert(3);
    skip_list.print();
    skip_list.remove(1);
    skip_list.print();
    skip_list.remove(2);
    skip_list.print();
    skip_list.remove(3);
    skip_list.print();
    return 0;
}