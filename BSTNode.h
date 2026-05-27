#pragma once
template <typename E>
class BSTNode {
public:
	E element;
	BSTNode<E>* left;
	BSTNode<E>* right;

	BSTNode(E element) {
		this->element = element;
		right = left = nullptr;
	}

	~BSTNode() {}

	E getElement() {
		return element;
	}

	void setElement(E element) {
		this->element = element;
	}

	BSTNode<E>* getLeft() {
		return left;
	}

	void setLeft(BSTNode<E>* left) {
		this->left = left;
	}

	BSTNode<E>* getRight() {
		return right;
	}

	void setright(BSTNode<E>* right) {
		this->right = right;
	}

	bool isLeaf() {
		return (left == nullptr) && (right == nullptr);
	}

	int childrenCount() {
		return (left != nullptr ? 1 : 0) + (right == nullptr ? 0 : 1);
	}

	BSTNode<E>* onlyChild() {
		return (left == nullptr ? right : left);
	}
};