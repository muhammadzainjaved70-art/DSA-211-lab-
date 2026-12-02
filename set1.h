#pragma once
#include<iostream>
template <typename T>
class set {
	template<typename U>
	struct node {
		U val;
		node<U>*left, *right, *parent;
		bool is_H;
	};
	node<T>*head;
	int n;
public:
	class iterator {
		node<T>*ptr;
		friend class set;
	public:
		T& operator*() {
			return ptr->val;
		}
		bool operator==(const iterator& it) {
			return ptr == it.ptr;
		}
		bool operator!=(const iterator& it) {
			return !(*this == it);
		}

		iterator& operator++() {
			if (!ptr->right->is_H) {
				ptr = ptr->right;
				if (ptr->left->is_H) {
					return *this;
				}
				else {
					while (1) {
						if (ptr->left->is_H) {
							return*this;
						}
						else {
							ptr = ptr->left;
						}
					}
				}
			}
			else {
				if (ptr->parent->is_H) {
					ptr = ptr->parent;
					return *this;
				}
				else {
					while (1) {
						if (ptr->val < ptr->parent->val) {
							ptr = ptr->parent;
							return *this;
						}
						else {
							ptr = ptr->parent;
						}
					}
				}
			}
		}
		iterator& operator--() {
			if (!ptr->left->is_H) {
				ptr = ptr->left;
				if (ptr->right->is_H) {
					return *this;
				}
				else {
					while (1) {
						if (ptr->right->is_H) {
							return*this;
						}
						else {
							ptr = ptr->right;
						}
					}
				}
			}
			else {
				if (ptr->parent->is_H) {
					ptr = ptr->parent;
					return *this;
				}
				else {
					while (1) {
						if (ptr->val > ptr->parent->val) {
							ptr = ptr->parent;
							return *this;
						}
						else {
							ptr = ptr->parent;
						}
					}
				}
			}
		}
	};
	iterator begin() {
		iterator it;
		it.ptr = head->left;
		return it;
	}
	iterator end() {
		iterator it;
		it.ptr = head;
		return it;
	}
	set() {
		head = new node<T>;
		head->left = head->right = head->parent = head;
		n = 0;
		head->is_H = true;
	}
	void insert(const T& v) {
		node<T>*temp;
		temp = new node<T>;
		temp->val = v;
		temp->left = temp->right = temp->parent = head;
		temp->is_H = false;
		n++;
		if (head->parent == head) {
			head->parent = temp;
			head->left = head->right = temp;
			temp->parent = head;
		}
		else {
			node<T>*ptr = head->parent;
			while (1) {
				if (temp->val < ptr->val) {
					if (ptr->left == head) {
						ptr->left = temp;
						temp->parent = ptr;
						if (temp->val < head->left->val) {
							head->left = temp;
						}
						else {
							head->right = temp;
						}
						break;
					}
					else {
						ptr = ptr->left;
					}
				}
				else {
					if (ptr->right == head) {
						ptr->right = temp;
						temp->parent = ptr;
						if (temp->val < head->left->val) {
							head->left = temp;
						}
						else {
							head->right = temp;
						}
						break;
					}
					else {
						ptr = ptr->right;
					}
				}
			}
		}
	}

	bool empty() {
		return n == 0;
	}
	int size() {
		return n;
	}
	iterator erase(iterator& it) {
		iterator it1 = ++it;
		if (it.ptr == head->left) {
			head->left = it1.ptr;
		}
		else if (it.ptr == head->right) {
			iterator it1 = ++it;
			head->right = it2.ptr;
		}
		if (it.ptr->left == head && it.ptr->right == head) {
			if (it.ptr->val < it.ptr->parent->val) {
				it.ptr->parent->left = head;
			}
			else {
				it.ptr->parent->right = head;
			}
			delete it.ptr;
		}
		else if (it.ptr->left == head && !(it.ptr->right->is_H)) {
			it.ptr->right->parent = it.ptr->parent;
			if (it.ptr->val < it.ptr->parent->val) {
				it.ptr->parent->left = it.ptr->right;
			}
			else {
				it.ptr->parent->right = it.ptr->right;
			}
			delete it.ptr;
		}
		else if (!(it.ptr->left->is_H) && (it.ptr->right->is_H)) {
			it.ptr->left->parent = it.ptr->parent;
			if (it.ptr->val < it.ptr->parent->val) {
				it.ptr->parent->left = it.ptr->left;
			}
			else {
				it.ptr->parent->right = it.ptr->left;
			}
			delete it.ptr;
		}
		else if (!(it.ptr->left->is_H) && !(it.ptr->right->is_H)) {
			iterator i;
			i = ++it;
			if (!i.ptr->right->is_H) {
				i.ptr->right->parent = i.ptr->parent;
				if (i.ptr->val < i.ptr->parent->val) {
					i.ptr->parent->left = i.ptr->right;
				}
				else {
					i.ptr->parent->right = i.ptr->right;
				}
				if (it.ptr->val < it.ptr->parent->val) {
					it.ptr->parent->left = i.ptr;
				}
				else {
					it.ptr->parent->right = i.ptr;
				}
				i.ptr->left = it.ptr->left;
				i.ptr->right = it.ptr->right;
				delete it.ptr;
			}
			else {
				if (i.ptr->val < i.ptr->parent->val) {
					i.ptr->parent->left = head;
				}
				else {
					i.ptr->parent->right = head;
				}
				if (it.ptr->val < it.ptr->parent->val) {
					it.ptr->parent->left = i.ptr;
				}
				else {
					it.ptr->parent->right = i.ptr;
				}
				i.ptr->left = it.ptr->left;
				i.ptr->right = it.ptr->right;
				delete it.ptr;
			}
		}
		return it1;
	}
};
