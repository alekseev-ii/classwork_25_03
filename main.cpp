#include "pevector.hpp"
#include <iostream>
#include <cstring>

using iknk::Vector;

bool testConstructAndDestruct(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  return true;
}

bool testDefaultVectorIsEmpty(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  return v.isEmpty();
}

bool testSizeOfEmptyVector(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  return !v.getSize();
}

bool testSizeOfNonEmptyVector(const char ** pname)
{
  *pname = __func__;
  constexpr size_t size = 2ull;
  try {
    Vector< int > v(size, 10);
    return v.getSize() == size;
  } catch (...) {
    throw;
  }
}

bool testCapacityOfVector(const char ** pname)
{
  *pname = __func__;
  constexpr size_t size = 2ull;
  try {
    Vector< int > v(size, 10);
    return v.getCapacity() == size;
  } catch (...) {
    throw;
  }
}

bool testPushBackOfVector(const char ** pname)
{
  *pname = __func__;
  try {
    Vector< int > v(2, 10);
    v.pushBack(7);
    return v[v.getSize() - 1] == 7;
  } catch (...) {
    throw;
  }
}

bool testPopBackOfVector(const char ** pname)
{
  *pname = __func__;
  try {
    Vector< int > v(2, 10);
    v.popBack();
    return v.getSize() == 1;
  } catch (...) {
    throw;
  }
}

bool testCopyConstructor(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  v.pushBack(1);
  v.pushBack(2);
  Vector< int > yav = v;
  if (v.isEmpty() || yav.isEmpty()) {
    throw std::logic_error("vectors excepted to be unempty");
  }
  return yav == v;
}

bool testCopyOperator(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  v.pushBack(1);
  v.pushBack(2);
  Vector< int > yav;
  yav.pushBack(3);
  yav.pushBack(4);
  yav.pushBack(5);
  try {
    yav = v;
  } catch (...) {
    return false;
  }
  if (v.isEmpty() || yav.isEmpty()) {
    throw std::logic_error("vectors excepted to be unempty");
  }
  return yav == v;
}

bool testSelfCopyOperator(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  v.pushBack(1);
  v.pushBack(2);
  size_t s = v.getSize();
  v = v;
  bool isGood = true;
  try {
    isGood = v.getSize() == s;
    isGood = isGood ? v.at(0) == 1 : false;
    isGood = isGood ? v.at(1) == 2 : false;
  } catch (...) {
    return false;
  }
  return isGood;
}

bool testMovingConstructor(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  v.pushBack(1);
  v.pushBack(2);
  int * p1 = std::addressof(v[0]);
  int * p2 = std::addressof(v[1]);
  size_t size = v.getSize();
  Vector< int > yav = std::move(v);
  return yav.getSize() == size &&
      std::addressof(yav[0]) == p1 &&
      std::addressof(yav[1]) == p2;
}

bool testMovingOperator(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  v.pushBack(1);
  v.pushBack(2);
  int * p1 = std::addressof(v[0]);
  int * p2 = std::addressof(v[1]);
  size_t size = v.getSize();
  Vector< int > yav;
  yav.pushBack(3);
  yav.pushBack(4);
  yav.pushBack(5);
  yav = std::move(v);
  return yav.getSize() == size &&
      std::addressof(yav[0]) == p1 &&
      std::addressof(yav[1]) == p2;
}

bool testSelfMovingOperator(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  v.pushBack(1);
  v.pushBack(2);
  int * p1 = std::addressof(v[0]);
  int * p2 = std::addressof(v[1]);
  size_t s = v.getSize();
  v = v;
  bool isGood = true;
  try {
    isGood = v.getSize() == s;
    isGood = isGood ? std::addressof(v.at(0)) == p1 : false;
    isGood = isGood ? std::addressof(v.at(1)) == p2 : false;
  } catch (...) {
    return false;
  }
  return isGood;
}

bool testElementAccess(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  v.pushBack(1);
  try {
    int & r = v[0];
    return v[0] == 1;
  } catch (...) {
    return false;
  }
}

bool testElementConstAccess(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  v.pushBack(1);
  const Vector< int > & rv = v;
  try {
    const int & r = rv[0];
    return v[0] == 1;
  } catch (...) {
    return false;
  }
}

bool testElementCheckedAccess(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  v.pushBack(10);
  try {
    int & r = v.at(0);
    return v.at(0) == 10;
  } catch (...) {
    return false;
  }
}

bool testElementCheckedConstAccess(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  v.pushBack(10);
  const Vector< int > & rv = v;
  try {
    const int & r = rv.at(0);
    return v.at(0) == 10;
  } catch (...) {
    return false;
  }
}

bool testElementCheckedOutOfBoundAccess(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  try {
    v.at(0);
    return false;
  } catch (const std::out_of_range & e) {
    const char * text = e.what();
    return std::strcmp("index out of range", text) == 0;
  } catch (...) {
    return false;
  }
}

bool testElementCheckedOutOfBoundConstAccess(const char ** pname)
{
  *pname = __func__;
  const Vector< int > v;
  try {
    v.at(0);
    return false;
  } catch (const std::out_of_range & e) {
    const char * text = e.what();
    return std::strcmp("index out of range", text) == 0;
  } catch (...) {
    return false;
  }
}

bool testSwap(const char ** pname)
{
  *pname = __func__;
  Vector< int > v1;
  v1.pushBack(1);
  v1.pushBack(2);
  Vector< int > v2;
  v2.pushBack(3);
  v2.pushBack(4);
  v2.pushBack(5);
  Vector< int > cv1 = v2, cv2 = v1;
  cv1.swap(cv2);
  return cv1 == v1 && cv1.getCapacity() == v1.getSize() &&
      cv2 == v2 && cv2.getCapacity() == v2.getSize();
}

bool testOperatorEqual(const char ** pname)
{
  *pname = __func__;
  Vector< int > v1;
  v1.pushBack(1);
  v1.pushBack(2);
  Vector< int > v2;
  v2.pushBack(3);
  v2.pushBack(4);
  v2.pushBack(5);
  Vector< int > v3 = v2;
  return !(v1 == v2) && (v3 == v2);
}

bool testPushFront(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  v.pushBack(1);
  v.pushBack(2);
  v.pushFront(0);
  bool isGood = v.getSize() == 3;
  for (size_t i = 0; isGood && i < v.getSize(); ++i) {
    isGood = v[i] == i;
  }
  return isGood;
}

bool testPush_back(const char ** pname)
{
  *pname = __func__;
  Vector< int > v;
  v.pushBack(0);
  v.push_back(1);
  bool isGood = v.getSize() == 2;
  for (size_t i = 0; isGood && i < v.getSize(); ++i) {
    isGood = v[i] == i;
  }
  return isGood;
}

int main()
{
  size_t failed = 0;
  using test_t = bool(*)(const char **);
  using case_t = std::pair< test_t, const char * >;
  case_t tests[] = {
    {testConstructAndDestruct, "Vector must be default constructable"},
    {testCopyConstructor, "Copy constructor must create Vector with same size and equal elements"},
    {testCopyOperator, "Copy operator must change exist Vector for same size and equal elements"},
    {testSelfCopyOperator, "Copy operator when calls for the same object must not change it"},
    {
      testMovingConstructor,
      "Moving constructor must construct Vector with same size and same addresses of elements"
    },
    {
      testMovingOperator,
      "Moving operator must change exist Vector with same size and same addresses of elements"
    },
    {testSelfMovingOperator, "Moving operator when calls for the same object must not change it"},
    {testDefaultVectorIsEmpty, "Default constructed Vector must be empty"},
    {testSizeOfEmptyVector, "Size of empty Vector must be zero"},
    {testSizeOfNonEmptyVector, "Size of non-empty vector must be greater than zero"},
    {testCapacityOfVector, "Capacity of non-empty vector must be greater than zero"},
    {testPushBackOfVector, "PushBack is wrong"},
    {testPopBackOfVector, "PopBack is wrong: size of vector is not the same the expected"},
    {testElementCheckedAccess, "Inbound access must return lvalue reference"},
    {testElementCheckedConstAccess, "Same as last, but const"},
    {
      testElementCheckedOutOfBoundAccess,
      "Out of bound access must generate exception with specific text"
    },
    {testElementCheckedOutOfBoundConstAccess, "Same as last, but const"},
    {testElementAccess, "operator[] must return lvalue reference"},
    {testElementConstAccess, "const operator[] must return const lvalue reference"},
    {testSwap, "swap must swap Vectors data, size and capacity"},
    {
      testOperatorEqual,
      "operator== must return true on equal vectors and false on non equal "
      "(vectors are equal if their size is equal and each element is equal"
    },
    {testPushFront, "PushFront must add element in front of Vector"},
    {testPush_back, "push_back must element in back of Vector (using copy and swap)"},
  };
  size_t count = sizeof(tests) / sizeof(case_t);
  for (size_t i = 0; i < count; i++) {
    const char * testName = nullptr;
    bool r = false;
    try {
      r = tests[i].first(&testName);
    } catch (const std::logic_error & e) {
      std::cout << "[NOT RUN] " << testName << "\n";
      std::cout << "\t" << "Reason: " << e.what() << "\n";
      ++failed;
      continue;
    }
    if (!r) {
      ++failed;
      std::cout << "[Fail] " << testName << "\n";
      std::cout << "\t" << tests[i].second << "\n";
    }
  }
  std::cout << "Summary:\n" << "\t" << (count - failed) << " passed\n";
  std::cout << "\t" << count << " total\n";
}
