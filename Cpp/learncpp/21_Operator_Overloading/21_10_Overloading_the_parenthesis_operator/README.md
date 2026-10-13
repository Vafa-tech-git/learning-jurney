# Overloading the Parenthesis Operator

## Overview
This exercise demonstrates how to overload `operator()` so an object can be used like a function.

## What This Program Does
The `MyString` class stores a string and allows the user to extract a substring with a custom call syntax:

```cpp
MyString s{ "Hello, world!" };
std::cout << s(7, 5) << '\n';
```

This returns the substring starting at index `7` with a length of `5`, which is `world`.

## Key Concepts

### 1. Function Call Operator
The parentheses operator lets an object act like a callable function.

### 2. Returning a View
The function returns a `std::string_view`, which is a lightweight non-owning view of the string.

### 3. Range Checking
The code uses `assert()` to ensure the requested substring stays within the valid bounds of the string.

## Example
```cpp
MyString s{ "Hello, world!" };
std::cout << s(7, 5) << '\n';
```

Output:
```cpp
world
```

## Notes
- The function-call operator is often used for functors and custom callable objects.
- Using assertions helps catch invalid indexes during development.
- This pattern is useful when you want a class to behave like a specialized function or accessor.
