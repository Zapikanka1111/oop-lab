#include <iostream>
using namespace std;

template <class T>
void reverseArray(T* arr, int size){
    for(int i = 0; i < size / 2; i++){
        T tmp = arr[i];
        arr[i] = arr[size - 1 - i];
        arr[size - 1 - i] = tmp;
    }
}

template <class T>
void printArray(const T* arr, int size){
    for(int i = 0; i < size; i++){
        cout << arr[i] << " ";
    }
    cout << endl;
}


template <class T>
struct Node{
    T data;
    Node<T>* next;

    Node(const T& value){
        data = value;
        next = nullptr;
    }
};


template <class T>
class Queue{
    private:
    Node<T>* head;
    Node<T>* tail;
    int count;

    public:
    Queue(){
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    ~Queue(){
        clear();
    }

    Queue(const Queue& other){
        head = nullptr;
        tail = nullptr;
        count = 0;
        Node<T>* cur = other.head;
        while(cur != nullptr){
            enqueue(cur->data);
            cur = cur->next;
        }
    }



    Queue& operator=(const Queue& other){
        if(this != &other){
            clear();
            Node<T>* cur = other.head;
            while(cur != nullptr){
                enqueue(cur->data);
                cur = cur->next;
            }
        }
        return *this;
    }

    void enqueue(const T& value){
        Node<T>* node = new Node<T>(value);
        if(tail == nullptr){
            head = node;
            tail = node;
        }
        else{
            tail->next = node;
            tail = node;
        }
        count++;
    }

    T dequeue(){
        if(head == nullptr){
            throw "Cherha porozhnia";
        }
        Node<T>* node = head;
        T value = node->data;
        head = head->next;
        if(head == nullptr){
            tail = nullptr;
        }
        delete node;
        count--;
        return value;
    }

    void print() const{
        if(head == nullptr){
            cout << "Cherha porozhnia" << endl;
            return;
        }
        cout << "Cherha: ";
        Node<T>* cur = head;
        while(cur != nullptr){
            cout << cur->data << " ";
            cur = cur->next;
        }
        cout << endl;
    }

    int getCount() const{
        return count;
    }

    bool isEmpty() const{
        return count == 0;
    }

    void clear(){
        while(head != nullptr){
            Node<T>* node = head;
            head = head->next;
            delete node;
        }
        tail = nullptr;
        count = 0;
    }
};


int main(){
    cout << "===== Zavdannia 1: shablon funktsii, inversiia masyvu =====" << endl;

    cout << "\n--- Komplekt danykh 1 ---" << endl;
    int a1[6] = {1, 2, 3, 4, 5, 6};
    double b1[4] = {1.5, 2.5, 3.5, 4.5};
    cout << "int do:     ";
    printArray(a1, 6);
    reverseArray(a1, 6);
    cout << "int pislia: ";
    printArray(a1, 6);
    cout << "double do:     ";
    printArray(b1, 4);
    reverseArray(b1, 4);
    cout << "double pislia: ";
    printArray(b1, 4);

    cout << "\n--- Komplekt danykh 2 ---" << endl;
    int a2[5] = {10, 20, 30, 40, 50};
    char c2[5] = {'a', 'b', 'c', 'd', 'e'};
    cout << "int do:     ";
    printArray(a2, 5);
    reverseArray(a2, 5);
    cout << "int pislia: ";
    printArray(a2, 5);
    cout << "char do:     ";
    printArray(c2, 5);
    reverseArray(c2, 5);
    cout << "char pislia: ";
    printArray(c2, 5);


    cout << "\n===== Zavdannia 2: shablonnyi klas Cherha =====" << endl;

    cout << "\n--- Komplekt danykh 1: Queue<int> ---" << endl;
    Queue<int> q1;
    q1.enqueue(10);
    q1.enqueue(20);
    q1.enqueue(30);
    q1.enqueue(40);
    q1.print();
    cout << "Kilkist elementiv: " << q1.getCount() << endl;

    Queue<int> q1copy = q1;
    cout << "Vyluchaiemo: " << q1.dequeue() << endl;
    cout << "Vyluchaiemo: " << q1.dequeue() << endl;
    cout << "Pislia vyluchennia:" << endl;
    q1.print();
    cout << "Kilkist elementiv: " << q1.getCount() << endl;
    cout << "Kopiia (ne zminylas):" << endl;
    q1copy.print();

    cout << "\n--- Komplekt danykh 2: Queue<double> ---" << endl;
    Queue<double> q2;
    q2.enqueue(1.5);
    q2.enqueue(2.5);
    q2.enqueue(3.5);
    q2.print();
    cout << "Kilkist elementiv: " << q2.getCount() << endl;

    while(!q2.isEmpty()){
        cout << "Vyluchaiemo: " << q2.dequeue() << endl;
    }
    q2.print();
    cout << "Kilkist elementiv: " << q2.getCount() << endl;

    try{
        q2.dequeue();
    }
    catch(const char* msg){
        cout << "Pomylka: " << msg << endl;
    }
}