#ifndef INCLUDED_MU_TINY_MYTYPEFORTESTING_HPP
#define INCLUDED_MU_TINY_MYTYPEFORTESTING_HPP

#include "mu/tiny/mock/NamedValueComparator.hpp"
#include "mu/tiny/mock/NamedValueCopier.hpp"

#include "mu/tiny/String.hpp"

// A type with a comparator and a copier, shared by the mock tests that need
// something to compare and copy.
class MyTypeForTesting
{
public:
  MyTypeForTesting(long val) { value = new long(val); }
  virtual ~MyTypeForTesting() { delete value; }
  long* value;
};

class MyTypeForTestingComparator : public mu::tiny::mock::NamedValueComparator
{
public:
  bool is_equal(const void* object1, const void* object2) override
  {
    const auto* obj1 = static_cast<const MyTypeForTesting*>(object1);
    const auto* obj2 = static_cast<const MyTypeForTesting*>(object2);
    return *(obj1->value) == *(obj2->value);
  }

  mu::tiny::String value_to_string(const void* object) override
  {
    const auto* obj = static_cast<const MyTypeForTesting*>(object);
    return mu::tiny::string_from(*(obj->value));
  }
};

class MyTypeForTestingCopier : public mu::tiny::mock::NamedValueCopier
{
public:
  void copy(void* dst, const void* src) override
  {
    auto* typed_dst = static_cast<MyTypeForTesting*>(dst);
    const auto* typed_src = static_cast<const MyTypeForTesting*>(src);
    *(typed_dst->value) = *(typed_src->value);
  }
};

#endif
