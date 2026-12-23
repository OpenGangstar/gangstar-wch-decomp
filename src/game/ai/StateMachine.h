#ifndef WCH_AI_STATE_MACHINE_H
#define WCH_AI_STATE_MACHINE_H

#include "../core/FrameInterfaces.h"
#include "../core/StateBase.h"
#include "../core/PlacementNew.h"

#if defined(__APPLE__)
// iPad 1.0.0 links Apple's libstdc++ (GCC 4.2): the stack is its
// std::vector<StateBase*>, adapted from stl_vector.h/vector.tcc (Copyright (C)
// 2001-2006 Free Software Foundation, Inc., GPL with the runtime exception).
// The members the iPad keeps out of line (it calls even size() and back())
// are noinline here.
namespace std {
void __throw_bad_alloc() __attribute__((noreturn));
void __throw_length_error(const char*) __attribute__((noreturn));
}
extern "C" void* memmove(void* destination, const void* source, unsigned int size);
void* operator new(unsigned long size);
void operator delete(void* pointer) throw();
namespace state_stack_detail {
// new_allocator<StateBase*>::allocate.
struct Allocator {
    __attribute__((noinline)) StateBase** allocate(unsigned long count, const void* = 0)
    {
        if (count > max_size())
            std::__throw_bad_alloc();
        return static_cast<StateBase**>(::operator new(count * sizeof(StateBase*)));
    }
    unsigned long max_size() const { return static_cast<unsigned long>(-1) / sizeof(StateBase*); }
};
// std::__copy<true, random_access_iterator_tag>::copy, for pointers.
__attribute__((noinline)) inline StateBase** copy(StateBase** first, StateBase** last, StateBase** result)
{
    memmove(result, first, sizeof(StateBase*) * (last - first));
    return result + (last - first);
}
// std::uninitialized_copy over trivial pointers.
__attribute__((noinline)) inline StateBase** uninitialized_copy(StateBase** first, StateBase** last,
                                                                 StateBase** result)
{
    return copy(first, last, result);
}
// std::__copy_backward<true, random_access_iterator_tag>::copy_b.
__attribute__((noinline)) inline StateBase** copy_backward(StateBase** first, StateBase** last,
                                                            StateBase** result)
{
    const long count = last - first;
    memmove(result - count, first, sizeof(StateBase*) * count);
    return result - count;
}
// __normal_iterator: the class around the pointer keeps the loop's reloads.
struct NormalIterator {
    StateBase** current;
    explicit NormalIterator(StateBase** const& value) : current(value) {}
    StateBase*& operator*() const { return *current; }
    NormalIterator& operator--() { --current; return *this; }
};
struct ReverseIterator {
    NormalIterator current;
    explicit ReverseIterator(StateBase** value) : current(value) {}
    NormalIterator base() const { return current; }
    StateBase*& operator*() const { NormalIterator copy = current; return *--copy; }
    ReverseIterator& operator++() { --current; return *this; }
};
__attribute__((noinline)) inline bool operator==(const ReverseIterator& x, const ReverseIterator& y)
{
    return x.base().current == y.base().current;
}
inline bool operator!=(const ReverseIterator& x, const ReverseIterator& y) { return !(x == y); }
// _Vector_base<StateBase*>: owns the storage.
struct VectorBase : Allocator {
    StateBase** first;
    StateBase** last;
    StateBase** limit;
    VectorBase() : Allocator(), first(0), last(0), limit(0) {}
    __attribute__((noinline)) ~VectorBase()
    {
        if (first)
            ::operator delete(first);
    }
};
}
struct StateStackPrefix : state_stack_detail::VectorBase {
    typedef state_stack_detail::ReverseIterator reverse_iterator;
    reverse_iterator rbegin() { return reverse_iterator(last); }
    reverse_iterator rend() { return reverse_iterator(first); }
    __attribute__((noinline)) unsigned int size() const { return last - first; }
    __attribute__((noinline)) StateBase*& back() { return *(last - 1); }
    __attribute__((noinline)) StateBase* const& back() const { return *(last - 1); }
    void pop_back() { --last; }
    __attribute__((noinline)) void push_back(StateBase* const& value)
    {
        if (last != limit) {
            // The library's placement new is throw(): it tests the address.
            if (last != 0)
                *last = value;
            ++last;
        } else
            _M_insert_aux(last, value);
    }
    __attribute__((noinline)) void _M_insert_aux(StateBase** position, StateBase* const& value)
    {
        if (last != limit) {
            if (last != 0)
                *last = *(last - 1);
            ++last;
            StateBase* copy = value;
            state_stack_detail::copy_backward(position, last - 2, last - 1);
            *position = copy;
        } else {
            const unsigned int oldSize = size();
            if (oldSize == max_size())
                std::__throw_length_error("vector::_M_insert_aux");
            unsigned int length = oldSize != 0 ? 2 * oldSize : 1;
            if (length < oldSize)
                length = max_size();
            StateBase** newFirst = allocate(length);
            StateBase** newLast = state_stack_detail::uninitialized_copy(first, position, newFirst);
            if (newLast != 0)
                *newLast = value;
            ++newLast;
            newLast = state_stack_detail::uninitialized_copy(position, last, newLast);
            if (first)
                ::operator delete(first);
            first = newFirst;
            last = newLast;
            limit = newFirst + length;
        }
    }
};
#else
struct StateStackPrefix;
// Native STLport storage helpers; their implementations remain external.
extern "C" void _ZN9stlp_priv12_Vector_baseIP9StateBaseSaIS2_EED1Ev(StateStackPrefix*) __attribute__((weak));
// Empty tag selecting the native pointer-copy specialization.
struct StatePointerCopyTag {};
extern "C" void _ZNSt6vectorIP9StateBaseSaIS1_EE18_M_insert_overflowEPS1_RKS1_RKSt11__true_typejb(
    StateStackPrefix*, StateBase**, StateBase* const&, const StatePointerCopyTag&,
    unsigned int, bool) __attribute__((weak));

// Observed STLport vector pointer triple, with cleanup delegated to its native base.
struct StateStackPrefix {
    StateBase** first;
    StateBase** last;
    StateBase** limit;
    StateStackPrefix() : first(0), last(0), limit(0) {}
    ~StateStackPrefix() { _ZN9stlp_priv12_Vector_baseIP9StateBaseSaIS2_EED1Ev(this); }
    unsigned int size() const { return last - first; }
    StateBase* back() const { return last[-1]; }
    void push_back(StateBase* const& value)
    {
        if (last != limit) {
            new (last) StateBase*(value);
            ++last;
        } else {
            _ZNSt6vectorIP9StateBaseSaIS1_EE18_M_insert_overflowEPS1_RKS1_RKSt11__true_typejb(
                this, last, value, StatePointerCopyTag(), 1, true);
        }
    }
};

#endif

class StateMachine : public IUpdatable, public IDrawable, public ISleepable {
public:
    StateMachine();
#if defined(__APPLE__) && defined(WCH_STATE_MACHINE_KEPT)
    static StateMachine* __attribute__((used)) getInstance()
#elif defined(__APPLE__)
    // Retail kept Application.cpp's copy; StateMachine.cpp emits none.
    static StateMachine* getInstance()
#else
    static StateMachine* __attribute__((used)) getInstance()
#endif
    {
        static StateMachine sm;
        return &sm;
    }
    virtual ~StateMachine();
    virtual void update(double timestamp);
    virtual void draw() const;
    virtual void draw2d() const;
    virtual int getDrawingLayer() const;
    virtual void sleep();
    virtual void wakeup();
    void _trace(const char*) const;
    double getTimeStamp() const;
    bool hasStates() const { return states.size() != 0; }
    bool isDrawable();
    void recurseDraw() const;
    void popState();
    void _pushState(StateBase* value);
    void _switchState(StateBase* value);
    template<class T> T* pushState()
    {
        T* value = new T;
        _pushState(value);
        return value;
    }
    template<class T> T* switchState()
    {
        T* value = new T;
        _switchState(value);
        return value;
    }
private:
    friend class Application;
    StateStackPrefix states;
    double timestamp;
    mutable int drawIndex;
    mutable bool drawing;
};

#endif
