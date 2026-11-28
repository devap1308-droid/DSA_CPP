#include <iostream>
#include <chrono>

using namespace std;

struct Node {
	int data;
	Node* next;
	Node* prev;
	Node(int val) : data(val), next(nullptr), prev(nullptr) {}

	/*CONSTRUCTOR*/
	Node(int val, Node* nextNode, Node* prevNode) {
		data = val;
		next = nextNode;
		prev = prevNode;

		if (prev != nullptr) {
			prev->next = this;
		}

		if (next != nullptr) {
			next->prev = this;
		}
	}
};

class DoublyLinkedList {
public:
	Node* head;
	Node* tail;

	DoublyLinkedList() : head(nullptr), tail(nullptr) {}

	void push_front(int val) {
		Node* newNode = new Node(val, head, nullptr);
		if (head == nullptr) {
			tail = newNode;
		}
		head = newNode;
	}

	void push_back(int val) {
		Node* newNode = new Node(val, nullptr, tail);
		if (tail == nullptr) {
			head = newNode;
		}
		tail = newNode;
	}

	void insert_after(Node* targetNode, int val) {
		if (targetNode == nullptr) {
			cout << "INVALID NODE POINTER";
			return;
		}
		Node* newNode = new Node(val, targetNode->next, targetNode);

		if (targetNode == tail) {
			tail = newNode;
		}
	}

	void print_data() {
		Node* current = head;
		int index = 0;

		while (current != nullptr && index < 15) {
			cout << "Index: " << index << ", Value: " << current->data << endl;
			current = current->next;
			index++;
		}
		if (current != nullptr) {
			cout << "truncated list, because of bechmark scale.\n";
		}
	}

	void clear() {
		Node* current = head;

		while (current != nullptr) {
			Node* nextNode = current->next;
			delete current;
			current = nextNode;

		}

		head = nullptr;
		tail = nullptr;
	}

	~DoublyLinkedList() {
		clear();
	}
};


int main() {
	DoublyLinkedList dll;

	cout << "------------------------------------------------------------\n";
	cout << "testing push_front\n";
	auto start = chrono::steady_clock::now();

	for (int i = 0; i < 20000; i++) {
		dll.push_front(213);
		dll.push_front(654);
		dll.push_front(12);
		dll.push_front(65);
		dll.push_front(23);
	}

	auto end = chrono::steady_clock::now();
	chrono::duration<double, milli>elapsed = end - start;
	cout << "Time taken:" << elapsed.count() << "ms\n";
	dll.print_data();
	dll.clear();

	cout << "------------------------------------------------------------\n";
	cout << "testing push_back\n";
	start = chrono::steady_clock::now();

	for (int i = 0; i < 20000; i++) {
		dll.push_back(213);
		dll.push_back(654);
		dll.push_back(12);
		dll.push_back(65);
		dll.push_back(23);
	}
	end = chrono::steady_clock::now();
	elapsed = end - start;
	cout << "Time taken:" << elapsed.count() << "ms\n";
	dll.print_data();
	dll.clear();

	cout << "------------------------------------------------------------\n";
	cout << "testing insert_after\n";

	dll.push_back(1);
	dll.push_back(1);

	start = chrono::steady_clock::now();

	for (int i = 0; i < 50000; i++) {
		dll.insert_after(dll.head, 999);
		dll.insert_after(dll.tail->prev, 1232);
	}

	end = chrono::steady_clock::now();
	elapsed = end - start;
	cout << "Time taken:" << elapsed.count() << "ms\n";
	dll.print_data();
	dll.clear();

	cout << "------------------------------------------------------------\n";
	cout << "testing all building methods\n";

	start = chrono::steady_clock::now();

	for (int i = 0; i < 20000; i++) {
		dll.push_back(1);
		dll.push_back(1);
		dll.push_front(2);
		dll.push_front(2);
		dll.insert_after(dll.head, 999);
		dll.insert_after(dll.tail->prev, 1232);
	}

	end = chrono::steady_clock::now();
	elapsed = end - start;
	cout << "Time taken:" << elapsed.count() << "ms\n";
	dll.print_data();
	dll.clear();

	cout << "------------------------------------------------------------\n";
	cout << "testing all building and deleting methods\n";

	start = chrono::steady_clock::now();

	for (int i = 0; i < 20000; i++) {
		dll.push_back(1);
		dll.push_back(1);
		dll.push_front(2);
		dll.push_front(2);
		dll.insert_after(dll.head, 999);
		dll.insert_after(dll.tail->prev, 1232);
	}

	end = chrono::steady_clock::now();
	elapsed = end - start;
	cout << "Build time taken:" << elapsed.count() << "ms\n";
	dll.print_data();

	start = chrono::steady_clock::now();

	dll.clear();

	end = chrono::steady_clock::now();
	elapsed = end - start;
	cout << "Delete time taken:" << elapsed.count() << "ms\n";

	cout << "------------------------------------------------------------\n";
	cout << "exiting program" << endl;

	return 0;
}