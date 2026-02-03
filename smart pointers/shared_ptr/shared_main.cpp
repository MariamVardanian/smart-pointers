#include <cassert>
#include <utility>
#include "shared_ptr.h"  // Your custom shared_ptr header

struct TestStruct {
    int value;
    TestStruct(int v) : value(v) {}
};

int main() {
    // 1. Default constructor
    myPtr::shared_ptr<TestStruct> sp_default;
    assert(sp_default.get() == nullptr);

    // 2. Parameterized constructor
    myPtr::shared_ptr<TestStruct> sp_param(new TestStruct(42));
    assert(sp_param.get() != nullptr);
    assert((*sp_param).value == 42);

    // 3. Copy constructor
    myPtr::shared_ptr<TestStruct> sp_copy(sp_param);
    assert(sp_copy.get() == sp_param.get());
    assert((*sp_copy).value == 42);

    // 4. Move constructor
    myPtr::shared_ptr<TestStruct> sp_move(std::move(sp_copy));
    assert(sp_move.get() != nullptr);
    assert((*sp_move).value == 42);
    assert(sp_copy.get() == nullptr);

    // 5. Copy assignment
    myPtr::shared_ptr<TestStruct> sp_assign;
    sp_assign = sp_param;
    assert(sp_assign.get() == sp_param.get());
    assert((*sp_assign).value == 42);

    // 6. Move assignment
    myPtr::shared_ptr<TestStruct> sp_move_assign;
    sp_move_assign = std::move(sp_assign);
    assert(sp_move_assign.get() != nullptr);
    assert((*sp_move_assign).value == 42);
    assert(sp_assign.get() == nullptr);

    // 7. operator*
    assert((*sp_param).value == 42);

    // 8. operator==
    assert(sp_param == sp_move_assign);

    // 9. get()
    assert(sp_param.get() == sp_move_assign.get());

    return 0;
}
