#include <iostream>
#include <string>
#include <cassert>
#include <string_view>

// MyString stores a std::string and supports a custom function-call syntax
// that returns a substring from a given starting index and length.
class MyString{
private:
	std::string m_str{};

public:
	// Overload the function-call operator so the object can be used like a function.
	std::string_view operator()(const int index, const int chars);

	MyString(std::string_view str = {}) : m_str(str) {}
};

std::string_view MyString::operator()(const int index, const int chars)
{
	// Ensure the starting index is valid.
	assert(index >= 0);

	// Ensure the requested substring does not go past the end of the string.
	assert(index + chars <= static_cast<int>(m_str.length()) && "MyString::operator(int, int): Substring is out of range");

	return std::string_view{m_str}.substr(index, chars);
}

int main(){
	MyString s{ "Hello, world!" };
	std::cout << s(7, 5) << '\n'; // Start at index 7 and return 5 characters.

	return 0;
}