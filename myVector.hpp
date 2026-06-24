#pragma once

#include <stdexcept>

//Implementic a version of vector for easiers memory manupulation in the classes that need to have a collection of objects, and to follow the main principles of object-oriented programing for single responsibility
//This is a template class has methods for adding, removing, containing, finding elements al well as the ctor-s, operator= functions and ~tor to deal with the object's lifespan

template <typename T>
class myVector
{
	T* content; //main field for the objects that the collection will contain
	size_t cSize; //number of used and filled fields in the collection
	size_t cCapacity; //maximum amount of elements in the collection
	bool resizable;

	void copyFrom(const myVector& other);
	void moveFrom(myVector& other);
	void resize(); //when the capacity is filled this method will be used to double the capacity of the collection
	void free();

public:
	myVector();
	myVector(size_t cCapacity, bool resizable = true);
	myVector(const myVector& other);
	myVector& operator=(const myVector& other);
	myVector(myVector&& other) noexcept;
	myVector& operator=(myVector&& other) noexcept;
	~myVector();

	void Add(const T& obj); //Makes a copy of the obj in the collection using the copy ctor of the class of the obj
	void Add(T&& obj); //This one makes a shallow copy, it's unsing the move ctor of the class of the obj
	void Remove(const T& obj); //removes obj from the collection 
	int FindIndex(const T& obj) const; //finds the index of the obj in the current array most of the info in the system will be stored in a global database so f.e. players that are not in any teams can be saved through sessions and not be lost deleated and so that it can prevent memory leak if the plaer is created dinamicly
	bool Contains(const T& obj) const; //returns t/f weather the passes obj is inside the collection
	void Clear();

	T& operator[](size_t index);
	const T& operator[](size_t index) const;
	size_t size() const;
	size_t capacity() const;
};

template<typename T>
inline void myVector<T>::copyFrom(const myVector& other)
{
	this->cSize = other.cSize;
	this->cCapacity = other.cCapacity;
	this->resizable = other.resizable;
	if (cCapacity > 0) 
	{
		content = new T[cCapacity];
		for (size_t i = 0; i < cSize; ++i)
		{
			content[i] = other.content[i];
		}
	}
	else 
	{
		content = nullptr;
	}
}

template<typename T>
inline void myVector<T>::moveFrom(myVector& other)
{
	this->content = other.content;
	this->cSize = other.cSize;
	this->cCapacity = other.cCapacity;
	this->resizable = other.resizable;

	//Nullifying the other object
	other.content = nullptr;
	other.cSize = 0;
	other.cCapacity = 0;
	other.resizable = true;
}

template<typename T>
inline void myVector<T>::resize()
{
	if (!resizable) return;

	size_t newCapacity = (cCapacity == 0) ? 10 : cCapacity * 2;

	T* newV = new T[newCapacity];
	for (size_t i = 0; i < cSize; i++)
	{
		newV[i] = std::move(content[i]); 
	}
	free();
	content = newV;

	cCapacity = newCapacity;
}

template<typename T>
inline void myVector<T>::free()
{
	delete[] content;
	content = nullptr;
}

template<typename T>
inline myVector<T>::myVector()
{
	cSize = 0;
	cCapacity = 0;
	content = nullptr;
	resizable = true;
}

template<typename T>
inline myVector<T>::myVector(size_t cCapacity, bool resizable)
	: cCapacity(cCapacity), resizable(resizable == false ? false : true)
{
	cSize = 0;
	content = cCapacity > 0 ? new T[cCapacity] : nullptr;
}

template <typename T>
myVector<T>::myVector(const myVector& other)
{
	copyFrom(other);
}

template <typename T>
myVector<T>& myVector<T>::operator=(const myVector& other)
{
	if (this != &other)
	{
		free();
		copyFrom(other);
	}
	return *this;
}

template <typename T>
myVector<T>::myVector(myVector&& other) noexcept
{
	moveFrom(other);
}

template <typename T>
myVector<T>& myVector<T>::operator=(myVector&& other) noexcept
{
	if (this != &other)
	{
		free();
		moveFrom(other);
	}
	return *this;
}

template<typename T>
inline myVector<T>::~myVector()
{
	free();
}

template <typename T>
void myVector<T>::Add(const T& obj)
{
	if (cSize >= cCapacity)
	{
		if (!resizable)
		{
			throw std::runtime_error("Error: You have reached the maximum cCapacity and the collection cannot be resized.");
		}
		resize();
	}

	content[cSize] = obj; 
	++cSize;
}

template <typename T>
void myVector<T>::Add(T&& obj)
{
	if (cSize >= cCapacity)
	{
		if (!resizable)
		{
			throw std::runtime_error("Error: You have reached the maximum cCapacity and the collection cannot be resized.");
		}
		resize();
	}

	content[cSize] = std::move(obj); 
	++cSize;
}

template <typename T>
void myVector<T>::Remove(const T& obj) //the logic of the remove is to move the element at the index of size-1 and then subtracting from size, while capacity stays the same.
{
	size_t targetIndex = cSize; //using the size as a temp value 
	for (size_t i = 0; i < cSize; ++i)
	{
		if (content[i] == obj)
		{
			targetIndex = i; 
			break;
		}
	}

	if (targetIndex == cSize) return;

	if (targetIndex < cSize - 1) 
	{
		content[targetIndex] = std::move(content[cSize - 1]);
	}

	content[cSize - 1] = T(); //setting the moved object that was removed as a default obj so that I do not have the same 2 poiners sharing same memory block

	--cSize;
}

template <typename T>
int myVector<T>::FindIndex(const T& obj) const //returns -1 if the obj is not found
{
	for (size_t i = 0; i < cSize; ++i)
	{
		if (content[i] == obj)
		{
			return static_cast<int>(i); 
		}
	}
	return -1; 
}

template <typename T>
bool myVector<T>::Contains(const T& obj) const
{
	return FindIndex(obj) != -1;
}

template <typename T>
T& myVector<T>::operator[](size_t index)
{
	if (index >= cSize)
	{
		throw std::out_of_range("Error: The index is not in the range of the collection!");
	}
	return content[index];
}

template <typename T>
const T& myVector<T>::operator[](size_t index) const
{
	if (index >= cSize) {
		throw std::out_of_range("Error: The index is not in the range of the collection!");
	}
	return content[index];
}

template <typename T>
size_t myVector<T>::size() const
{
	return cSize;
}

template <typename T>
size_t myVector<T>::capacity() const
{
	return cCapacity;
}

template <typename T>
void myVector<T>::Clear()
{
	for (size_t i = 0; i < cSize; ++i)
	{
		content[i] = T(); //Resets the vector to be filled with fefault obj, because the program uses mostly pointers
	}
	cSize = 0;
}