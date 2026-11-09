// Singleton: A template class defining a Singleton pattern that
// others inherit from.
#pragma once

template <typename T>
class Singleton
{
public:
	// Define the public GetInstance() function to return the instance
	static T& GetInstance()
	{
		static T instance;
		return instance;
	}

	// Explicitly delete copy and move constructors to prevent accidental duplicates
	Singleton(const Singleton&) = delete;
	Singleton& operator=(const Singleton&) = delete;

protected:
	// "Privatise" the constructor and destructor
	Singleton() = default;
	virtual ~Singleton() = default;
};
