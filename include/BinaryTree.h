#ifndef BINARYTREE_H
#define BINARYTREE_H

#include <vector>
#include <iostream>


#include <iomanip>
#include <string>

template <typename T>
class BinaryTree {
private:
	int _depth = 0;
	std::vector<std::vector<T>> _tree;
public:
	void setDepth(int depth) {

		_depth = depth;
		
		_tree.resize(depth + 1);
		
		for (int n = 0; n <= depth; n++) {
		
			_tree[n].resize(n + 1);
		
		}
	}


	void setNode(int n, int i, T value) 
	{
	
		_tree[n][i] = value;
	}


	T getNode(int n, int i) {
	
		return _tree[n][i];
	}

	void display() {

		for (int n = 0; n <= _depth; n++) 
		{
			for (int i = 0; i <= n; i++)
			{
				std::cout << _tree[n][i] << " ";
			}
			std::cout << std::endl;
		}

		std::cout << std::endl;

		for (int n = 0; n <= _depth; n++) {
			std::cout << std::string((_depth - n) * 4, ' ');
			for (int i = 0; i <= n; i++) {
				std::cout << std::setw(8) << _tree[n][i];
			}
			std::cout << std::endl;

			if (n < _depth) {
				std::cout << std::string((_depth - n) * 4 + 5, ' ');
				for (int i = 0; i <= n; i++) {
					std::cout << "/   \\   ";
				}
				std::cout << std::endl;
			}
		}
	}
};



#endif
