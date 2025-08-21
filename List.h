#ifndef LIST_H
#define LIST_H

#include <iostream>
#include <string>
#include "Node.h"
#include <string> 
#include <sstream>

using namespace std;

template <class T>
class List{

public:

	// constructor
	List():head(nullptr){ }

	// destructor
	~List(){
		Node<T> *cursor = head;
		while (cursor != nullptr){
			cursor = cursor->getNext();
			delete head;
			head = cursor;
		}	
	}

	Node<T> * getHead(){
		return head;
	}

	// mutators
	void insert(T val){
		if (contains(val))
			return;

		//make a new node
		Node<T> *newNode = new Node<T>(val);

		// is the list empty?
		if (head == nullptr){
			head = newNode;
			return;
		}

		// are we comparing to the first element in the list?
		// need to overload relational operators for the Stock class
		if (head->getValue() > newNode->getValue()){
			newNode->setNext(head);
			head = newNode;
		}
		else{ //find the right spot
      	Node<T> *cursor = head;
      	while ( (cursor->getNext() != nullptr) && (cursor->getNext()->getValue() < val)){
         	cursor = cursor->getNext();
      	}
      	newNode->setNext(cursor->getNext());
      	cursor->setNext(newNode);
   	}
   return;
	} 

	void remove(string key){
		if (!contains(key)){
			return;
		}
		Node<T> *cursor;
		Node<T> *temp;

		//is the list empty?
   	if (head == nullptr){
      	return;
   	}

		// are we comparing to the first element on the list?
		if (head->getValue().getKey() == key) {
			temp = head;
			head = head->getNext();
			delete temp;
		}
		else{//find the right spot
      	Node<T> *cursor = head;
      	while ( (cursor->getNext() != nullptr) && (cursor->getNext()->getValue().getKey() < key)){
         	cursor = cursor->getNext();
      	}
			if (cursor->getNext()->getValue().getKey() == key){
				temp = cursor->getNext();
         	cursor->setNext(cursor->getNext()->getNext());
				delete temp;
			}
   	}
   	return;
	}

	void remove(T val){
		if (!contains(val)){
			return;
		}
		else{
		}
		Node<T> *cursor;
		Node<T> *temp;

		//is the list empty?
   	if (head == nullptr){
      	return;
   	}


		// are we comparing to the first element on the list?
		if (head->getValue() == val) {
			temp = head;
			head = head->getNext();
			delete temp;
		}
		else{//find the right spot
      	Node<T> *cursor = head;
      	while ( (cursor->getNext() != nullptr) && (cursor->getNext()->getValue() < val)){
         	cursor = cursor->getNext();
      	}
			if (cursor->getNext()->getValue() == val){
				temp = cursor->getNext();
				cursor->setNext(cursor->getNext()->getNext());
				delete temp;
			}
   	}
   	return;
	}


	// returns a pointer to the node containing the desired key value
	// or a nullptr if not found
	Node<T>*  find(string key){
		Node<T> *cursor = head;
		while (cursor != nullptr){
			if (cursor->getValue().getKey() == key){
				return cursor;
			}
			cursor = cursor->getNext();
		}
		return nullptr;
	}

	bool contains(string key){
		Node<T> *cursor = head;
		while (cursor != nullptr){
			if (cursor->getValue().getKey() == key){
				return true;
			}
			cursor = cursor->getNext();
		}
		return false;
	}

	bool contains(T val){
		Node<T> *cursor = head;
		while (cursor != nullptr){
			if (cursor->getValue() == val)
				return true;
			cursor = cursor->getNext();
		}
		return false;
	}

	string display() const{
		ostringstream send_string;
		Node <T> *cursor = head;
		if (head == nullptr) send_string << "empty list ";
		while (cursor != nullptr){
			send_string << cursor->getValue() << endl;
			cursor = cursor->getNext();
		}
		send_string << endl;
		return send_string.str();
	}

private:
	Node<T> * head;
};


#endif

