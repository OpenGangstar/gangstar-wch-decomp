/*
 *
 * Copyright (c) 1994
 * Hewlett-Packard Company
 *
 * Copyright (c) 1996,1997
 * Silicon Graphics Computer Systems, Inc.
 *
 * Copyright (c) 1997
 * Moscow Center for SPARC Technology
 *
 * Copyright (c) 1999
 * Boris Fomitchev
 *
 * This material is provided "as is", with absolutely no warranty expressed
 * or implied. Any use is at your own risk.
 *
 * Permission to use or copy this software for any purpose is hereby granted
 * without fee, provided the above notices are retained on all copies.
 * Permission to modify the code and to distribute modified code is granted,
 * provided the above notices are retained, and a notice that the code was
 * modified is included with the above copyright notice.
 *
 */

// Modified: restricted native TouchIDList ABI view adapted from STLport
// _list.h/_alloc.h. This is not a recovered source wrapper/inheritance claim.
// Only the observed default stateless-allocator path is supplied. Vendor
// allocator, sort and clear implementations remain real native imports.
#ifndef WCH_INPUT_TOUCH_ID_LIST_SUPPORT_H
#define WCH_INPUT_TOUCH_ID_LIST_SUPPORT_H
#include "../core/NativeAllocator.h"
#include "../core/PlacementNew.h"
#include "../app/ApplicationStorage.h"

// STLport node types, also used directly by other units' local lists.
namespace stlp_priv {
struct _List_node_base {
    _List_node_base* _M_next;
    _List_node_base* _M_prev;
};
template<class T> struct _List_node;
template<> struct _List_node<long> : _List_node_base {
    long _M_data;
};
}

#if defined(__APPLE__)
// iPad 1.0.0 links Apple's libstdc++ (GCC 4.2): TouchIDList is its
// std::list<long>, adapted from stl_list.h/list.tcc (Copyright (C) 2001-2006
// Free Software Foundation, Inc., GPL with the runtime exception). The node
// hook/transfer/swap and __throw_bad_alloc come from the system library; the
// template members the iPad keeps out of line are noinline here.
namespace std {
struct _List_node_base {
    _List_node_base* _M_next;
    _List_node_base* _M_prev;
    static void swap(_List_node_base& x, _List_node_base& y);
    void transfer(_List_node_base* first, _List_node_base* last);
    void hook(_List_node_base* position);
};
void __throw_bad_alloc() __attribute__((noreturn));
}
void* operator new(unsigned long size);
void operator delete(void* pointer) throw();
namespace touch_id_list_detail {
typedef std::_List_node_base NodeBase;
struct Node : NodeBase {
    long _M_data;
};
// new_allocator<_List_node<long> >::allocate.
struct Allocator {
    __attribute__((noinline)) Node* allocate(unsigned long count, const void* = 0)
    {
        if (count > max_size())
            std::__throw_bad_alloc();
        return static_cast<Node*>(::operator new(count * sizeof(Node)));
    }
    unsigned long max_size() const { return static_cast<unsigned long>(-1) / sizeof(Node); }
};
struct ListImpl : Allocator {
    NodeBase _M_node;
    ListImpl() : Allocator(), _M_node() {}
};
struct Iterator {
    NodeBase* _M_node;
    Iterator() : _M_node() {}
    explicit Iterator(NodeBase* node) : _M_node(node) {}
    long& operator*() const { return static_cast<Node*>(_M_node)->_M_data; }
    Iterator& operator++() { _M_node = _M_node->_M_next; return *this; }
    bool operator==(const Iterator& other) const { return _M_node == other._M_node; }
    bool operator!=(const Iterator& other) const { return _M_node != other._M_node; }
};
struct ConstIterator {
    const NodeBase* _M_node;
    ConstIterator() : _M_node() {}
    explicit ConstIterator(const NodeBase* node) : _M_node(node) {}
    ConstIterator(const Iterator& other) : _M_node(other._M_node) {}
    const long& operator*() const { return static_cast<const Node*>(_M_node)->_M_data; }
    ConstIterator& operator++() { _M_node = _M_node->_M_next; return *this; }
    bool operator==(const ConstIterator& other) const { return _M_node == other._M_node; }
    // Written through operator== for the operand order of retail's compares.
    bool operator!=(const ConstIterator& other) const { return !(*this == other); }
};
// std::__distance<_List_const_iterator<long> > (0x509ac).
__attribute__((noinline)) inline int distance(ConstIterator first, ConstIterator last)
{
    int count = 0;
    while (first != last) {
        ++first;
        ++count;
    }
    return count;
}
// _List_base<long>: owns the sentinel and frees the nodes.
struct ListBase {
    typedef touch_id_list_detail::NodeBase NodeBase;
    typedef touch_id_list_detail::Node Node;

    ListImpl _M_impl;

    ListBase() : _M_impl() { _M_init(); }
    ~ListBase() { _M_clear(); }
    void _M_init()
    {
        _M_impl._M_node._M_next = &_M_impl._M_node;
        _M_impl._M_node._M_prev = &_M_impl._M_node;
    }
    __attribute__((noinline)) void _M_clear()
    {
        Node* current = static_cast<Node*>(_M_impl._M_node._M_next);
        while (current != &_M_impl._M_node) {
            Node* node = current;
            current = static_cast<Node*>(current->_M_next);
            ::operator delete(node);
        }
    }
};
}
struct TouchIDList : touch_id_list_detail::ListBase {
    typedef touch_id_list_detail::Iterator iterator;
    typedef touch_id_list_detail::ConstIterator const_iterator;

    TouchIDList() {}
    TouchIDList(const TouchIDList& other) : touch_id_list_detail::ListBase()
    {
        for (const_iterator current = other.begin(); current != other.end(); ++current)
            push_back(*current);
    }

    iterator begin() { return iterator(_M_impl._M_node._M_next); }
    const_iterator begin() const { return const_iterator(_M_impl._M_node._M_next); }
    iterator end() { return iterator(&_M_impl._M_node); }
    const_iterator end() const { return const_iterator(&_M_impl._M_node); }
    bool empty() const { return _M_impl._M_node._M_next == &_M_impl._M_node; }
    unsigned int size() const { return touch_id_list_detail::distance(begin(), end()); }
    void swap(TouchIDList& other) { NodeBase::swap(_M_impl._M_node, other._M_impl._M_node); }

    __attribute__((noinline)) void push_back(const long& value) { _M_insert(end(), value); }

    __attribute__((noinline)) void splice(iterator position, TouchIDList&, iterator i)
    {
        iterator j = i;
        ++j;
        if (position == i || position == j)
            return;
        _M_transfer(position, i, j);
    }

    __attribute__((noinline)) void merge(TouchIDList& other)
    {
        if (this != &other) {
            // last1 first and the plain sentinel test give retail's compare operands.
            iterator last1 = end();
            iterator first1 = begin();
            iterator first2 = other.begin();
            iterator last2 = other.end();
            while (first1._M_node != &_M_impl._M_node && first2 != last2)
                if (*first2 < *first1) {
                    iterator next = first2;
                    _M_transfer(first1, first2, ++next);
                    first2 = next;
                } else
                    ++first1;
            if (first2 != last2)
                _M_transfer(last1, first2, last2);
        }
    }

    __attribute__((noinline)) void sort()
    {
        // Do nothing if the list has length 0 or 1.
        if (_M_impl._M_node._M_next != &_M_impl._M_node &&
            _M_impl._M_node._M_next->_M_next != &_M_impl._M_node) {
            TouchIDList carry;
            // The 64 buckets are raw nodes, constructed and destroyed here: a named
            // pointer in the last loop makes ivopts keep it (retail counts it down
            // from the end; the implicit array destructor starts one element lower).
            NodeBase tmp[64];
            NodeBase* list = &tmp[0];
            do
                new (list) TouchIDList;
            while (++list != &tmp[64]);
            NodeBase* fill = &tmp[0];
            NodeBase* counter;
            do {
                carry.splice(carry.begin(), *this, begin());
                for (counter = &tmp[0]; counter != fill && !reinterpret_cast<TouchIDList*>(counter)->empty(); ++counter) {
                    reinterpret_cast<TouchIDList*>(counter)->merge(carry);
                    carry.swap(*reinterpret_cast<TouchIDList*>(counter));
                }
                carry.swap(*reinterpret_cast<TouchIDList*>(counter));
                if (counter == fill)
                    ++fill;
            } while (!empty());
            for (counter = &tmp[1]; counter != fill; ++counter)
                reinterpret_cast<TouchIDList*>(counter)->merge(*reinterpret_cast<TouchIDList*>(counter - 1));
            swap(*reinterpret_cast<TouchIDList*>(fill - 1));
            NodeBase* last = &tmp[64];
            do {
                --last;
                reinterpret_cast<TouchIDList*>(last)->~TouchIDList();
            } while (last != &tmp[0]);
        }
    }

private:
    Node* _M_create_node(const long& value)
    {
        Node* node = _M_impl.allocate(1);
        // The library's placement new is throw(): it tests the address.
        long* data = &node->_M_data;
        if (data != 0)
            *data = value;
        return node;
    }
    void _M_insert(iterator position, const long& value)
    {
        Node* node = _M_create_node(value);
        node->hook(position._M_node);
    }
    void _M_transfer(iterator position, iterator first, iterator last)
    {
        position._M_node->transfer(first._M_node, last._M_node);
    }
    TouchIDList& operator=(const TouchIDList&);
};
#else
namespace std {
template<> stlp_priv::_List_node<long>* allocator<stlp_priv::_List_node<long> >::allocate(unsigned int, const void*) __attribute__((weak));
}
struct TouchIDList;
extern "C" {
void _ZN9stlp_priv10_List_baseIlSaIlEE5clearEv(TouchIDList*) __attribute__((weak));
void _ZN9stlp_priv7_S_sortIlSaIlESt4lessIlEEEvRSt4listIT_T0_ET1_(TouchIDList&, std::less<long>) __attribute__((weak));
}
namespace touch_id_list_detail {
typedef stlp_priv::_List_node_base NodeBase;
typedef stlp_priv::_List_node<long> Node;
typedef std::allocator<Node> Allocator;
// Adapted _STLP_alloc_proxy: EBO allocator base plus the sentinel value.
struct AllocProxy : Allocator {
    NodeBase _M_data;
    AllocProxy(const Allocator& allocator, NodeBase value)
        : Allocator(allocator), _M_data(value) {}
    Node* allocate(unsigned int count) {
        return static_cast<Allocator&>(*this).allocate(count, 0);
    }
};
struct Iterator {
    NodeBase* _M_node;
    explicit Iterator(NodeBase* node) : _M_node(node) {}
    Iterator() : _M_node(0) {}
    Iterator(const Iterator& other) : _M_node(other._M_node) {}
    long& operator*() const { return static_cast<Node*>(_M_node)->_M_data; }
    Iterator& operator++() { _M_node = _M_node->_M_next; return *this; }
};
struct ConstIterator {
    NodeBase* _M_node;
    explicit ConstIterator(NodeBase* node) : _M_node(node) {}
    ConstIterator(const Iterator& other) : _M_node(other._M_node) {}
    const long& operator*() const { return static_cast<Node*>(_M_node)->_M_data; }
    ConstIterator& operator++() { _M_node = _M_node->_M_next; return *this; }
    bool operator==(ConstIterator other) const { return _M_node == other._M_node; }
    bool operator!=(ConstIterator other) const { return _M_node != other._M_node; }
};
// Adapted STLport input-iterator distance dispatch, preserving its copy boundary.
inline int distance_input(const ConstIterator& first, const ConstIterator& last) {
    int count = 0;
    ConstIterator current(first);
    while (current != last) { ++current; ++count; }
    return count;
}
inline int distance(ConstIterator first, ConstIterator last) {
    return distance_input(first, last);
}
}
struct TouchIDList {
    typedef touch_id_list_detail::NodeBase NodeBase;
    typedef touch_id_list_detail::Node Node;
    typedef touch_id_list_detail::Allocator Allocator;
    typedef touch_id_list_detail::Iterator iterator;
    typedef touch_id_list_detail::ConstIterator const_iterator;

    TouchIDList() : _M_node(Allocator(), NodeBase()) { _M_empty_initialize(); }
    TouchIDList(const TouchIDList& other) : _M_node(Allocator(), NodeBase()) {
        _M_empty_initialize();
        for (const_iterator current = other.begin(); current != other.end(); ++current)
            insert(end(), *current);
    }
    ~TouchIDList() { _ZN9stlp_priv10_List_baseIlSaIlEE5clearEv(this); }
    iterator begin() { return iterator(_M_node._M_data._M_next); }
    const_iterator begin() const { return const_iterator(_M_node._M_data._M_next); }
    iterator end() { return iterator(&_M_node._M_data); }
    const_iterator end() const {
        return const_iterator(const_cast<NodeBase*>(&_M_node._M_data));
    }
    iterator insert(iterator position, const long& value) {
        NodeBase* node = _M_create_node(value);
        NodeBase* next = position._M_node;
        NodeBase* previous = next->_M_prev;
        node->_M_next = next;
        node->_M_prev = previous;
        previous->_M_next = node;
        next->_M_prev = node;
        return iterator(node);
    }
    unsigned int size() const {
        unsigned int result = touch_id_list_detail::distance(begin(), end());
        return result;
    }
    void push_back(const long& value) { insert(end(), value); }
    void sort() {
        _ZN9stlp_priv7_S_sortIlSaIlESt4lessIlEEEvRSt4listIT_T0_ET1_(*this, std::less<long>());
    }
    touch_id_list_detail::AllocProxy _M_node;
private:
    void _M_empty_initialize() {
        _M_node._M_data._M_next = &_M_node._M_data;
        _M_node._M_data._M_prev = _M_node._M_data._M_next;
    }
    NodeBase* _M_create_node(const long& value) {
        Node* node = _M_node.allocate(1);
        new (&node->_M_data) long(value);
        return node;
    }
    TouchIDList& operator=(const TouchIDList&);
};
typedef char TouchListNodeBaseExtent[sizeof(stlp_priv::_List_node_base) == 8 ? 1 : -1];
typedef char TouchListNodeExtent[sizeof(stlp_priv::_List_node<long>) == 12 ? 1 : -1];
typedef char TouchListProxyExtent[sizeof(touch_id_list_detail::AllocProxy) == 8 ? 1 : -1];
typedef char TouchListExtent[sizeof(TouchIDList) == 8 ? 1 : -1];
typedef char TouchListLessExtent[sizeof(std::less<long>) == 1 ? 1 : -1];
typedef char TouchListSentinelOffset[__builtin_offsetof(touch_id_list_detail::AllocProxy, _M_data) == 0 ? 1 : -1];
typedef char TouchListValueOffset[__builtin_offsetof(stlp_priv::_List_node<long>, _M_data) == 8 ? 1 : -1];
#endif
#endif
