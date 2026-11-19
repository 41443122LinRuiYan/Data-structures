#include<iostream>
#include<cstdlib>
using namespace std;
template<class T>
class ChainNode;
template<class T>
class Queue;
template<class T>
class Chain
{
friend class Queue<T>;
private:
	ChainNode<T>* first;
public:
	Chain() { first = 0; }//建構子,空的鍊
	~Chain();//解構子
	bool IsEmpty()const { return first == 0; }
	//定義其他方法
	int IndexOf(const T& theElement) const;
	void Insert(int theIndex, const T& theElement);
	void Delete(int theIndex);
	void Display()const;
};
template<class T>
Chain<T>::~Chain() {//解構時,刪除所有節點
	while (first != nullptr) {//如果鍊不是空的
		ChainNode<T>* next = first->link;
		delete first;//刪除節點;
		first = next;
	}
}
template<class T>
int Chain<T>::IndexOf(const T& theElement) const {
	ChainNode<T>* Now_Node = first;
	int index = 0;
	while (Now_Node != nullptr) {
		if (Now_Node->data == theElement) {
			return index;
		}
		Now_Node = Now_Node->link;
		index++;
	}
	return -1;
}
template<class T>
void Chain<T>::Display() const {
	if (IsEmpty()) {
		cout << "目前串列是空的！" << endl;
		return;
	}
	ChainNode<T>* current = first;
	cout << "目前串列內容：";
	while (current != nullptr) {
		cout << current->data << " -> ";
		current = current->link;
	}
	cout << "NULL" << endl;
}
template<class T>
void Chain<T>::Insert(int theIndex, const T& theElement){
	if (theIndex < 0) throw "Bad insert index";
	//新增到前端
	if (theIndex == 0) {
		first = new ChainNode<T>(theElement, first);
	}
	else {
		ChainNode<T>* Now_Node = first;
		//尋找新元素的位置
		for (int i = 0; i < theIndex - 1; i++) {
			if (Now_Node == 0) throw "Bad insert index";
			Now_Node = Now_Node->link;
		}
		if (Now_Node == nullptr) throw "Bad insert index";
		//新增在目前節點後面
		Now_Node->link = new ChainNode<T>(theElement, Now_Node->link);
	}
}
template<class T>
void Chain<T>::Delete(int theIndex) {
	if (first == nullptr ||theIndex<0) throw "沒有可以刪除的節點";
	ChainNode<T>* deleteNode;
	if (theIndex == 0) {
		//刪除鍊的第一個節點
		deleteNode = first;
		first = first->link;
	}
	else {
		//用現在的節點取得之前的節點
		ChainNode<T>* Now_Node = first;
		for (int i = 0; i < theIndex - 1&&Now_Node->link!=nullptr; i++) {
			Now_Node = Now_Node->link;
		}
		if (Now_Node->link != nullptr) {
			deleteNode = Now_Node->link;
			Now_Node->link = deleteNode->link;
		}
		else {
			return;
		}
	}
	delete deleteNode;
}


template<class T>
class ChainNode
{
friend class Chain<T>;
friend class Queue<T>;
private:
	T data;
	ChainNode<T>* link;
public:
	ChainNode():link(nullptr){}
	ChainNode(const T& data) :data(data),link(nullptr) {}
	ChainNode(const T& data, ChainNode<T>* link) :data(data), link(link) {}
};

template<class T>
class Queue

{

private:

	int QueueCapacity = -1;



public:
	Chain<T> list;
	Queue() {};

	bool IsEmpty() {

		if (QueueCapacity == -1) {

			return true;

		}

		return false;

	};



	T& Top() {

		if (IsEmpty() || list.first == nullptr) {

			cout << "目前串列是空的！" << endl;

			throw "Stack is empty";

		}

		ChainNode<T>* Now_Node = list.first;

		return Now_Node->data;

	}

	T& Rear() {

		if (IsEmpty() || list.first == nullptr) {

			cout << "目前串列是空的！" << endl;

			throw "Stack is empty";

		}

		ChainNode<T>* Now_Node = list.first;

		while (Now_Node->link != nullptr) {

			Now_Node = Now_Node->link;

		}

		return Now_Node->data;

	}

	void Push(const T& item) {

		list.Insert(++QueueCapacity, item);



	};

	void Pop() {
		cout << Top() << endl;;
		list.Delete(0);
		--QueueCapacity;
	};



	void Display() {

		if (IsEmpty()) {

			cout << "目前串列是空的！" << endl;

			return;

		}

		ChainNode<T>* current = list.first; // 加上 list.

		cout << "目前串列內容：";

		while (current != nullptr) {

			cout << current->data << " -> ";

			current = current->link;

		}

		cout << "NULL" << endl;

	}

};



int main(void) {
	Queue<int> q;
	int n;
	int x;

	while (true)
	{
		cout << "====Queue Menu====" << endl;
		cout << "1.Push" << endl;
		cout << "2.Pop" << endl;
		cout << "3.Front" << endl;
		cout << "4.Rear" << endl;
		cout << "5.IsEmpty" << endl;
		cout << "6.Display" << endl;
		cout << "0.Exit" << endl;
		cout << "Enter your choice: ";
		cin >> n;

		switch (n)
		{
		case 1:
			cout << "Enter value to push: ";
			cin >> x;
			q.Push(x);
			cout << "Push successful!" << endl;
			break;

		case 2:
			cout << "Enter value to Pop: ";
			q.Pop();
			break;

		case 3:
			if (!q.IsEmpty()) {
				cout << "Front element: " << q.Top() << endl;
			}
			else {
				cout << "目前佇列是空的！" << endl;
			}
			break;

		case 4:
			if (!q.IsEmpty()) {
				cout << "Rear element: " << q.Rear() << endl;
			}
			else {
				cout << "目前佇列是空的！" << endl;
			}
			break;

		case 5:
			if (q.IsEmpty()) {
				cout << "Queue is empty." << endl;
			}
			else {
				cout << "Queue is not empty." << endl;
			}
			break;

		case 6:
			q.Display();
			break;

		case 0:
			return 0;

		default:
			cout << "無效的選項，請重新輸入。" << endl;
			break;
		}
	}
}