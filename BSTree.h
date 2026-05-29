#pragma once

#include <stdexcept>
#include <iostream>;
#include "BSTNode.h";
#include "DLinkedList.h";

//Usar Diccionary.h, Pair.h, List.h, ArrayList.h. DLinkedList.h, DNode.h
template <typename E>
class BSTree {
private:
	BSTNode<E>* root;
	int size;

	void preorder(BSTNode<E>* current) {
		if (current == nullptr)
			return;
		cout << current->element << " ";
		preorder(current->left);
		preorder(current->right);
	}

	void postorder(BSTNode<E>* current) {
		if (current == nullptr)
			return;
		postorder(current->left);
		postorder(current->right);
		cout << current->element << " ";
	}

	void enorder(BSTNode<E>* current) {
		if (current == nullptr)
			return;
		enorder(current->left);
		cout << current->element << " ";
		enorder(current->right);
	}

	BSTNode<E>* insertAux(BSTNode<E>* current, E element) {
		if (current == nullptr)
			return new BSTNode<E>(element);
		if (element == current->element)
			throw runtime_error("Duplicated element");
		if (element < current->element)
			current->left = insertAux(current->left, element);
		else
			current->right = insertAux(current->right, element);
		return current;
	}

	E findAux(BSTNode<E>* current, E element) {
		if (current == nullptr)
			throw runtime_error("Element not found");
		if (current->element == element)
			return current->element;
		if (element < current->element)
			return findAux(current->left, element);
		else
			return findAux(current->right, element);
	}

	BSTNode<E>* removeAux(BSTNode<E>* current, E element, E* result) {
		if (current == nullptr)
			throw runtime_error("Element not found.");
		if (element < current->element) {
			current->left = removeAux(current->left, element, result);
			return current;
		}
		if (element > current->element) {
			current->right = removeAux(current->right, element, result);
			return current;
		}
		*result = current->element;
		if (current->childrenCount() == 0) {
			delete current;
			return nullptr;
		}
		if (current->childrenCount() == 1) {
			BSTNode<E>* child = current->onlyChild();
			delete current;
			return child;
		}
		BSTNode<E>* successor = getSuccssor(current);
		swap(successor, current);
		current->right = removeAux(current->right, element, result);
		return current;
	}

	BSTNode<E>* getSuccessor(BSTNode<E>* current) {
		BSTNode<E>* successor = current->right;
		while (successor->left != nullptr)
			successor = successor->left;
		return successor;
	}

	void swap(BSTNode<E>* n1, BSTNode<E>* n2) {
		E temp = n1->element;
		n1->element = n2->element;
		n2->element = temp;
	}

	void clearAux(BSTNode<E>* current) {
		if (current == nullptr)
			return;
		clearAux(current->left);
		clearAux(current->right);
		delete current;
	}

	void getElementsAux(BSTNode<E>* current, List<E>* elements) {
		if (current == nullptr)
			return;
		getElementsAux(current->left, elements);
		elements->append(current->element);
		getElementsAux(current->right, elements);
	}

	void printAux(BSTNode<E>* current) {
		if (current == nullptr)
			return;
		cout << "(";
		printAux(current->left);
		cout << " " << current->element << " ";
		printAux(current->right);
		cout << ")";
	}

	int height(BSTNode<E>* current) {
		if (current == nullptr)
			return 0;
		int lh = height(current->left);
		int rh = height(current->right);
		return (lh > rh ? lh : rh) + 1;
		//if (lf > rh)
			//return 1 + lf;
		//return 1 + rh;
	}

public:
	BSTree() {
		root = nullptr;
		size = 0;
	}

	~BSTree() {
		clear();
	}

	void insert(E element) {
		root = insertAux(root, element);
		size++;
	}

	E findRe(E element) {
		return findAux(root, element);
	}
	//clear, getSize, isEmpty, print, getElements, min, max, setElement

	E findIter(E element) {
		BSTNode<E>* current = root;
		while (current != nullptr) {
			if (element == current->element)
				return current->element;
			if (element < current->element)
				current = current->left;
			else
				current = current->right;
		}
		throw runtime_error("Element not found.");
	}

	E remove(E element) {
		E result;
		root = removeAux(root, element, &result);
		size--;
		return result;
	}

	bool contains(E element) {
		BSTNode<E>* current = root;
		while (current != nullptr) {
			if (element == current->element)
				return true;
			if (element < current->element)
				current = current->left;
			else
				current = current->right;
		}
		return false;
	}

	void clear() {
		clearAux(root);
		root = nullptr;
		size = 0;
	}

	List<E>* getElements() {
		List<E>* elements = new DLinkedList<E>();
		getElementsAux(root, elements);
		return elements;
	}
	int getSize() {
		return size;
	}

	bool isEmpty() {
		return size == 0;
	}

	void print() {
		printAux(root);
	}

	int getHeight() {
		return height(root);
	}

	E* getElement(E element) {
		return findIter(element);
	}

	int count(BSTNode<E>* current) {
		if (current == nullptr)
			return 0;
		return 1 + count(current->left) + count(current->right);
	}

	int leafCount(BSTNode<E>* current) {
		if (current == nullptr)
			return 0;
		if (current->left == nullptr && current->right == nullptr)
			return 1;
		return leafCount(current->left) + leafCount(current->right);
	}

	int internalCount(BSTNode <E>* current) {
		if (current == nullptr)
			return 0;
		if (current->left != nullptr || current->right != nullptr)
			return 1 + internalCount(current->left) + internalCount(current->right);
		return 0;
	}

	E min(BSTNode<E>* current) { //recursion
		if (current == nullptr)
			throw runtime_error("Empty tree");
		if (current->left == nullptr)
			return current->element;
		return min(current->left);
	}

	E minIter(BSTNode<E>* current) { //iteracion
		if (current == nullptr)
			throw runtime_error("Empty tree");
		while (current->left != nullptr)
			current = current->left;
		return current->element;
	}
};
