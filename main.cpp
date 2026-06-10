#include <iostream>
#include <exception>

class SmartArray {

public:
	//constructor
	SmartArray(size_t size) :
		SmartArray(size,0)
	{};

	//general methods
	int getElement(size_t index) {
		if (index < getSize()) {					//we can get element
			return data[index];
		}
		else {										//we can not get element
			throw std::runtime_error("Invalid index");
		}
	}

	void addElement(int element) {
		size_t TotalSize = getSize(),
			CurrPosition = getCurrentPosition();
		if (TotalSize > CurrPosition) {				//ok, we can add
			data[CurrPosition] = element;
			increaseCurrentPosition();
		}
		else {										//no ok, we can not add
			throw std::runtime_error("Array is full");
		}
	}
	//prohibition of copying. It's not required for the main code and task, but in theory it should be prohibited -_-
	SmartArray(const SmartArray&) = delete;
	SmartArray& operator=(const SmartArray&) = delete;

	//destructor
	~SmartArray() {
		delete[] data;
	}

private:
	//constructor
	SmartArray(size_t size, size_t currentPosition) :
		size(size),
		currentPosition(currentPosition),
		data(new int[size])
	{};

	//general methods
	size_t getCurrentPosition() const {
		return currentPosition;
	}
	size_t getSize() const {
		return size;
	}
	void increaseCurrentPosition() {
		++currentPosition;
	}


	//general variables
	size_t size;
	size_t currentPosition;
	int* data;

};


int main() {
	setlocale(LC_ALL, "RUSSIAN");

	try {
		SmartArray arr(5);
		arr.addElement(1);
		arr.addElement(4);
		arr.addElement(155);
		arr.addElement(14);
		arr.addElement(15);
		std::cout << arr.getElement(1) << std::endl;
	}
	catch (const std::exception& ex) {
		std::cout << ex.what() << std::endl;
	}

	return EXIT_SUCCESS;
}