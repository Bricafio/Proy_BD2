#include <iostream>
using namespace std;

template<typename T>
struct Node {
    int LEVEL;
    T VALUE;
    Node<T>** NEXT_AT;

    int randomLevel(int max_level){
        int level = 0;
        for (int i = 0; i <= max_level; i++) level += rand() % 2;
        return level;
    };
   
    Node(int max_level=0, T value = 0, bool sentinel = false){
        if (sentinel) this->LEVEL = max_level;
        else this->LEVEL = randomLevel(max_level);
        this->VALUE = value;
        this->NEXT_AT = new Node<T>*[LEVEL + 1];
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

template<typename T>
class SkipList{
private:
    int MAX_LEVEL;
    Node<T>* SENTINEL;
    Node<T>* NIL;

public:
    SkipList(int max_level = 0){
        this->MAX_LEVEL = max_level;
        this->SENTINEL = new Node<T>(MAX_LEVEL, (T)-2e5, true);
        this->NIL = new Node<T>(MAX_LEVEL, (T)2e5, true);
        for (int i = MAX_LEVEL; i >= 0; i--) SENTINEL->NEXT_AT[i] = NIL;
    };

    void insert(T value){
        Node<T>* new_node = new Node<T>(MAX_LEVEL, (T)value);
        Node<T>* curr_node = SENTINEL;
        int curr_level = new_node->LEVEL;
        while ( curr_level >= 0 ) {
            if (
                curr_node->NEXT_AT[curr_level] == nullptr ||
                curr_node->NEXT_AT[curr_level]->VALUE > new_node->VALUE
            ){
                Node<T>* temp = curr_node->NEXT_AT[curr_level];
                curr_node->NEXT_AT[curr_level] = new_node;
                new_node->NEXT_AT[curr_level] = temp;
                curr_level--;
            }
            else curr_node = curr_node->NEXT_AT[curr_level];
        };
    };

    bool search(T value){
        int curr_level = MAX_LEVEL;
        Node<T>* curr_node = SENTINEL;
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

    void remove(T value){
        int curr_level = MAX_LEVEL;
        Node<T>* curr_node = SENTINEL;
        Node<T>* prev_node = curr_node;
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
        Node<T>* curr_node;
        for (int i = MAX_LEVEL; i >= 0; i--){
            curr_node = SENTINEL->NEXT_AT[i];
            cout << "Nivel [" << i << "]: SENTINEL -> ";
            while(curr_node->NEXT_AT[i] != nullptr){
                cout << curr_node->VALUE << " -> ";
                curr_node = curr_node->NEXT_AT[i];
            }
            cout << "NIL" << endl;
        }
        cout << endl;   
    };

    ~SkipList(){
        Node<T>* curr_node = SENTINEL;
        while(curr_node->NEXT_AT[0] != nullptr){
            Node<T>* delete_node = curr_node;
            curr_node = curr_node->NEXT_AT[0];
            delete delete_node;
        }
        delete curr_node;
    };
};

int main()
{
    srand(time(NULL));
    SkipList<int> skip_list1(10);
    skip_list1.insert(2);
    skip_list1.insert(20);
    skip_list1.insert(50);
    skip_list1.print();

    SkipList<char> skip_list2(10);
    skip_list2.insert('a');
    skip_list2.insert('d');
    skip_list2.insert('b');
    skip_list2.print();

    SkipList<float> skip_list3(10);
    skip_list3.insert(22.89f);
    skip_list3.insert(14.50f);
    skip_list3.insert(3.14f);
    skip_list3.print();

    return 0;
}