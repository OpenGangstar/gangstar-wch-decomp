// Apple's libstdc++ (GCC 4.2.1) std::list and std::map, which iPad 1.0.0 uses
// where the Android build has fixed arrays or STLport containers.
// Adapted from stl_list.h, list.tcc, stl_tree.h, stl_map.h, stl_pair.h and
// new_allocator.h: Copyright (C) 2001-2006 Free Software Foundation, Inc.,
// GPL with the runtime exception; portions Copyright (c) 1994 Hewlett-Packard
// Company and Copyright (c) 1996,1997 Silicon Graphics Computer Systems, Inc.
// Only the members this game uses are supplied. The node hook/unhook, tree
// rebalancing and __throw_bad_alloc come from the system library.
// Include it after TouchIDListSupport.h when both are needed. Do not include it
// together with Application.cpp's local copies of the same templates.
#ifndef WCH_CORE_LIBSTDCXX_CONTAINERS_H
#define WCH_CORE_LIBSTDCXX_CONTAINERS_H
#if defined(__APPLE__)
#include "PlacementNew.h"
#include "../app/ApplicationStorage.h" // std::allocator and std::less, shared with the STLport views

void* operator new(unsigned long size);
void operator delete(void* pointer) throw();

namespace std {
void __throw_bad_alloc() __attribute__((noreturn));
}

namespace __gnu_cxx {
template<class T> class new_allocator {
public:
    new_allocator() throw() {}
    new_allocator(const new_allocator&) throw() {}
    template<class U> new_allocator(const new_allocator<U>&) throw() {}
    ~new_allocator() throw() {}
    T* allocate(unsigned long count, const void* = 0)
    {
        if (__builtin_expect(count > this->max_size(), false))
            std::__throw_bad_alloc();
        return static_cast<T*>(::operator new(count * sizeof(T)));
    }
    void deallocate(T* pointer, unsigned long) { ::operator delete(pointer); }
    unsigned long max_size() const throw() { return static_cast<unsigned long>(-1) / sizeof(T); }
    void construct(T* pointer, const T& value) 
    {
        // The library's placement new is throw(), so it tests the address.
        if (pointer != 0)
            ::new (static_cast<void*>(pointer)) T(value);
    }
    void destroy(T* pointer) { pointer->~T(); }
};
}

namespace std {
template<class A, class B> struct pair {
    typedef A first_type;
    typedef B second_type;
    A first;
    B second;
    pair() : first(), second() {}
    pair(const A& a, const B& b) : first(a), second(b) {}
};
template<class P> struct _Select1st {
    const typename P::first_type& operator()(const P& value) const { return value.first; }
};

struct input_iterator_tag {};
struct bidirectional_iterator_tag : input_iterator_tag {};
template<class I> struct iterator_traits {
    typedef typename I::iterator_category iterator_category;
    typedef typename I::difference_type difference_type;
};
template<class I> typename iterator_traits<I>::difference_type
__distance(I first, I last, input_iterator_tag)
{
    typename iterator_traits<I>::difference_type count = 0;
    while (first != last) {
        ++first;
        ++count;
    }
    return count;
}
template<class I> inline typename iterator_traits<I>::difference_type distance(I first, I last)
{
    return std::__distance(first, last, typename iterator_traits<I>::iterator_category());
}

#if !defined(WCH_INPUT_TOUCH_ID_LIST_SUPPORT_H) // which declares it too (without unhook)
struct _List_node_base {
    _List_node_base* _M_next;
    _List_node_base* _M_prev;
    void hook(_List_node_base* position);
    void unhook();
};
#endif
template<class T> struct _List_node : _List_node_base {
    T _M_data;
};
template<class T> struct _List_iterator {
    typedef _List_iterator _Self;
    typedef _List_node<T> _Node;
    typedef int difference_type;
    typedef bidirectional_iterator_tag iterator_category;
    _List_node_base* _M_node;
    _List_iterator() : _M_node() {}
    explicit _List_iterator(_List_node_base* node) : _M_node(node) {}
    T& operator*() const { return static_cast<_Node*>(_M_node)->_M_data; }
    T* operator->() const { return &static_cast<_Node*>(_M_node)->_M_data; }
    _Self& operator++() { _M_node = _M_node->_M_next; return *this; }
    bool operator==(const _Self& other) const { return _M_node == other._M_node; }
    bool operator!=(const _Self& other) const { return _M_node != other._M_node; }
};
template<class T> struct _List_const_iterator {
    typedef _List_const_iterator _Self;
    typedef const _List_node<T> _Node;
    typedef int difference_type;
    typedef bidirectional_iterator_tag iterator_category;
    const _List_node_base* _M_node;
    _List_const_iterator() : _M_node() {}
    explicit _List_const_iterator(const _List_node_base* node) : _M_node(node) {}
    _List_const_iterator(const _List_iterator<T>& other) : _M_node(other._M_node) {}
    const T& operator*() const { return static_cast<_Node*>(_M_node)->_M_data; }
    _Self& operator++() { _M_node = _M_node->_M_next; return *this; }
    bool operator==(const _Self& other) const { return _M_node == other._M_node; }
    bool operator!=(const _Self& other) const { return _M_node != other._M_node; }
};

template<class T, class A> class _List_base {
protected:
    typedef __gnu_cxx::new_allocator<_List_node<T> > _Node_alloc_type;
    struct _List_impl : public _Node_alloc_type {
        _List_node_base _M_node;
        _List_impl() : _Node_alloc_type(), _M_node() {}
    };
    _List_impl _M_impl;
    _List_node<T>* _M_get_node() { return _M_impl.allocate(1); }
    void _M_put_node(_List_node<T>* node) { _M_impl.deallocate(node, 1); }
public:
    __gnu_cxx::new_allocator<T> _M_get_Tp_allocator() const
    {
        return __gnu_cxx::new_allocator<T>(static_cast<const _Node_alloc_type&>(_M_impl));
    }
    _List_base() : _M_impl() { _M_init(); }
    ~_List_base() { _M_clear(); }
    void _M_clear();
    void _M_init()
    {
        _M_impl._M_node._M_next = &_M_impl._M_node;
        _M_impl._M_node._M_prev = &_M_impl._M_node;
    }
};
template<class T, class A> void _List_base<T, A>::_M_clear()
{
    typedef _List_node<T> _Node;
    _Node* current = static_cast<_Node*>(_M_impl._M_node._M_next);
    while (current != &_M_impl._M_node) {
        _Node* node = current;
        current = static_cast<_Node*>(current->_M_next);
        _M_get_Tp_allocator().destroy(&node->_M_data);
        _M_put_node(node);
    }
}

template<class T, class A = allocator<T> > class list : protected _List_base<T, A> {
    typedef _List_base<T, A> _Base;
protected:
    typedef _List_node<T> _Node;
    using _Base::_M_impl;
    using _Base::_M_put_node;
    using _Base::_M_get_node;
    using _Base::_M_get_Tp_allocator;
public:
    typedef _List_iterator<T> iterator;
    typedef _List_const_iterator<T> const_iterator;
    list() : _Base() {}
    list(const list& other) : _Base()
    {
        // Written with iterator, not const_iterator: that is retail's compare order.
        list& source = const_cast<list&>(other);
        iterator last = source.end();
        for (iterator i = source.begin(); i != last; ++i)
            push_back(*i);
    }
    iterator begin() { return iterator(_M_impl._M_node._M_next); }
    const_iterator begin() const { return const_iterator(_M_impl._M_node._M_next); }
    iterator end() { return iterator(&_M_impl._M_node); }
    const_iterator end() const { return const_iterator(&_M_impl._M_node); }
    bool empty() const { return _M_impl._M_node._M_next == &_M_impl._M_node; }
    unsigned long size() const { return std::distance(begin(), end()); }
    T& front() { return *begin(); }
    T& back()
    {
        iterator last = end();
        last._M_node = last._M_node->_M_prev;
        return *last;
    }
    void push_back(const T& value) { _M_insert(end(), value); }
    void pop_front() { _M_erase(begin()); }
    iterator erase(iterator position);
    void clear()
    {
        _Base::_M_clear();
        _Base::_M_init();
    }
protected:
    _Node* _M_create_node(const T& value)
    {
        _Node* node = _M_get_node();
        _M_get_Tp_allocator().construct(&node->_M_data, value);
        return node;
    }
    void _M_insert(iterator position, const T& value)
    {
        _Node* node = _M_create_node(value);
        node->hook(position._M_node);
    }
    void _M_erase(iterator position)
    {
        position._M_node->unhook();
        _Node* node = static_cast<_Node*>(position._M_node);
        _M_get_Tp_allocator().destroy(&node->_M_data);
        _M_put_node(node);
    }
};
template<class T, class A> typename list<T, A>::iterator list<T, A>::erase(iterator position)
{
    iterator result = iterator(position._M_node->_M_next);
    _M_erase(position);
    return result;
}

enum _Rb_tree_color { _S_red = false, _S_black = true };
struct _Rb_tree_node_base {
    _Rb_tree_color _M_color;
    _Rb_tree_node_base* _M_parent;
    _Rb_tree_node_base* _M_left;
    _Rb_tree_node_base* _M_right;
};
template<class V> struct _Rb_tree_node : _Rb_tree_node_base {
    V _M_value_field;
};
_Rb_tree_node_base* _Rb_tree_increment(_Rb_tree_node_base* node);
_Rb_tree_node_base* _Rb_tree_decrement(_Rb_tree_node_base* node);
void _Rb_tree_insert_and_rebalance(const bool left, _Rb_tree_node_base* node,
    _Rb_tree_node_base* parent, _Rb_tree_node_base& header);
_Rb_tree_node_base* _Rb_tree_rebalance_for_erase(_Rb_tree_node_base* const node,
    _Rb_tree_node_base& header);

template<class V> struct _Rb_tree_iterator {
    typedef _Rb_tree_iterator _Self;
    typedef _Rb_tree_node<V>* _Link_type;
    _Rb_tree_node_base* _M_node;
    _Rb_tree_iterator() : _M_node() {}
    explicit _Rb_tree_iterator(_Link_type node) : _M_node(node) {}
    V& operator*() const { return static_cast<_Link_type>(_M_node)->_M_value_field; }
    V* operator->() const { return &static_cast<_Link_type>(_M_node)->_M_value_field; }
    _Self& operator++() { _M_node = _Rb_tree_increment(_M_node); return *this; }
    _Self operator++(int)
    {
        _Self result = *this;
        _M_node = _Rb_tree_increment(_M_node);
        return result;
    }
    _Self& operator--() { _M_node = _Rb_tree_decrement(_M_node); return *this; }
    bool operator==(const _Self& other) const { return _M_node == other._M_node; }
    bool operator!=(const _Self& other) const { return _M_node != other._M_node; }
};

template<class V> struct _Rb_tree_const_iterator {
    typedef _Rb_tree_const_iterator _Self;
    typedef const _Rb_tree_node<V>* _Link_type;
    const _Rb_tree_node_base* _M_node;
    _Rb_tree_const_iterator() : _M_node() {}
    explicit _Rb_tree_const_iterator(_Link_type node) : _M_node(node) {}
    _Rb_tree_const_iterator(const _Rb_tree_iterator<V>& other) : _M_node(other._M_node) {}
    const V& operator*() const { return static_cast<_Link_type>(_M_node)->_M_value_field; }
    const V* operator->() const { return &static_cast<_Link_type>(_M_node)->_M_value_field; }
    bool operator==(const _Self& other) const { return _M_node == other._M_node; }
    bool operator!=(const _Self& other) const { return _M_node != other._M_node; }
};

template<class K, class V, class KeyOfValue, class Compare, class A = allocator<V> > class _Rb_tree {
    typedef __gnu_cxx::new_allocator<_Rb_tree_node<V> > _Node_allocator;
protected:
    typedef _Rb_tree_node_base* _Base_ptr;
    typedef _Rb_tree_node<V>* _Link_type;
    typedef const _Rb_tree_node<V>* _Const_Link_type;
public:
    typedef _Rb_tree_iterator<V> iterator;
    typedef _Rb_tree_const_iterator<V> const_iterator;
protected:
    template<class C, bool IsPod = false> struct _Rb_tree_impl : public _Node_allocator {
        C _M_key_compare;
        _Rb_tree_node_base _M_header;
        unsigned long _M_node_count;
        _Rb_tree_impl(const _Node_allocator& a = _Node_allocator(), const C& compare = C())
            : _Node_allocator(a), _M_key_compare(compare), _M_header(), _M_node_count(0)
        {
            _M_header._M_color = _S_red;
            _M_header._M_parent = 0;
            _M_header._M_left = &_M_header;
            _M_header._M_right = &_M_header;
        }
    };
    _Rb_tree_impl<Compare> _M_impl;

    __gnu_cxx::new_allocator<V> get_allocator() const
    {
        return __gnu_cxx::new_allocator<V>(static_cast<const _Node_allocator&>(_M_impl));
    }
    _Link_type _M_get_node() { return _M_impl.allocate(1); }
    void _M_put_node(_Link_type node) { _M_impl.deallocate(node, 1); }
    _Link_type _M_create_node(const V& value)
    {
        _Link_type node = _M_get_node();
        get_allocator().construct(&node->_M_value_field, value);
        return node;
    }
    void destroy_node(_Link_type node)
    {
        get_allocator().destroy(&node->_M_value_field);
        _M_put_node(node);
    }
    _Base_ptr& _M_root() { return _M_impl._M_header._M_parent; }
    _Base_ptr& _M_leftmost() { return _M_impl._M_header._M_left; }
    _Base_ptr& _M_rightmost() { return _M_impl._M_header._M_right; }
    _Link_type _M_begin() { return static_cast<_Link_type>(_M_impl._M_header._M_parent); }
    _Link_type _M_end() { return static_cast<_Link_type>(&_M_impl._M_header); }
    static const V& _S_value(const _Rb_tree_node_base* node) { return static_cast<_Const_Link_type>(node)->_M_value_field; }
    static const K& _S_key(const _Rb_tree_node_base* node) { return KeyOfValue()(_S_value(node)); }
    static _Link_type _S_left(_Base_ptr node) { return static_cast<_Link_type>(node->_M_left); }
    static _Link_type _S_right(_Base_ptr node) { return static_cast<_Link_type>(node->_M_right); }

    iterator _M_insert(_Base_ptr x, _Base_ptr p, const V& value);
    void _M_erase(_Link_type x);
public:
    _Rb_tree() {}
    ~_Rb_tree() { _M_erase(_M_begin()); }
    iterator begin() { return iterator(static_cast<_Link_type>(_M_impl._M_header._M_left)); }
    iterator end() { return iterator(static_cast<_Link_type>(&_M_impl._M_header)); }
    unsigned long size() const { return _M_impl._M_node_count; }
    pair<iterator, bool> _M_insert_unique(const V& value);
    iterator _M_insert_unique(iterator position, const V& value);
    void erase(iterator position);
    unsigned long erase(const K& key);
    void erase(iterator first, iterator last);
    void clear()
    {
        _M_erase(_M_begin());
        _M_leftmost() = _M_end();
        _M_root() = 0;
        _M_rightmost() = _M_end();
        _M_impl._M_node_count = 0;
    }
    iterator find(const K& key);
    iterator lower_bound(const K& key);
    iterator upper_bound(const K& key);
    pair<iterator, iterator> equal_range(const K& key);
};

#define WCH_RB_TEMPLATE template<class K, class V, class KoV, class C, class A>
#define WCH_RB_TREE _Rb_tree<K, V, KoV, C, A>
WCH_RB_TEMPLATE typename WCH_RB_TREE::iterator
WCH_RB_TREE::_M_insert(_Base_ptr x, _Base_ptr p, const V& value)
{
    bool insertLeft = (x != 0 || p == _M_end() || _M_impl._M_key_compare(KoV()(value), _S_key(p)));
    _Link_type z = _M_create_node(value);
    _Rb_tree_insert_and_rebalance(insertLeft, z, p, this->_M_impl._M_header);
    ++_M_impl._M_node_count;
    return iterator(z);
}
WCH_RB_TEMPLATE void WCH_RB_TREE::_M_erase(_Link_type x)
{
    // Erase without rebalancing.
    while (x != 0) {
        _M_erase(_S_right(x));
        _Link_type y = _S_left(x);
        destroy_node(x);
        x = y;
    }
}
WCH_RB_TEMPLATE pair<typename WCH_RB_TREE::iterator, bool>
WCH_RB_TREE::_M_insert_unique(const V& value)
{
    _Link_type x = _M_begin();
    _Link_type y = _M_end();
    bool less = true;
    while (x != 0) {
        y = x;
        less = _M_impl._M_key_compare(KoV()(value), _S_key(x));
        x = less ? _S_left(x) : _S_right(x);
    }
    iterator j = iterator(y);
    if (less) {
        if (j == begin())
            return pair<iterator, bool>(_M_insert(x, y, value), true);
        else
            --j;
    }
    if (_M_impl._M_key_compare(_S_key(j._M_node), KoV()(value)))
        return pair<iterator, bool>(_M_insert(x, y, value), true);
    return pair<iterator, bool>(j, false);
}
WCH_RB_TEMPLATE typename WCH_RB_TREE::iterator
WCH_RB_TREE::_M_insert_unique(iterator position, const V& value)
{
    if (position._M_node == _M_end()) {
        if (size() > 0 && _M_impl._M_key_compare(_S_key(_M_rightmost()), KoV()(value)))
            return _M_insert(0, _M_rightmost(), value);
        else
            return _M_insert_unique(value).first;
    } else if (_M_impl._M_key_compare(KoV()(value), _S_key(position._M_node))) {
        // First, try before...
        iterator before = position;
        if (position._M_node == _M_leftmost())
            return _M_insert(_M_leftmost(), _M_leftmost(), value);
        else if (_M_impl._M_key_compare(_S_key((--before)._M_node), KoV()(value))) {
            if (_S_right(before._M_node) == 0)
                return _M_insert(0, before._M_node, value);
            else
                return _M_insert(position._M_node, position._M_node, value);
        } else
            return _M_insert_unique(value).first;
    } else if (_M_impl._M_key_compare(_S_key(position._M_node), KoV()(value))) {
        // ... then try after.
        iterator after = position;
        if (position._M_node == _M_rightmost())
            return _M_insert(0, _M_rightmost(), value);
        else if (_M_impl._M_key_compare(KoV()(value), _S_key((++after)._M_node))) {
            if (_S_right(position._M_node) == 0)
                return _M_insert(0, position._M_node, value);
            else
                return _M_insert(after._M_node, after._M_node, value);
        } else
            return _M_insert_unique(value).first;
    } else
        return position;
}
WCH_RB_TEMPLATE void WCH_RB_TREE::erase(iterator position)
{
    _Link_type y = static_cast<_Link_type>(
        _Rb_tree_rebalance_for_erase(position._M_node, this->_M_impl._M_header));
    destroy_node(y);
    --_M_impl._M_node_count;
}
WCH_RB_TEMPLATE unsigned long WCH_RB_TREE::erase(const K& key)
{
    pair<iterator, iterator> range = equal_range(key);
    const unsigned long oldSize = size();
    erase(range.first, range.second);
    return oldSize - size();
}
WCH_RB_TEMPLATE void WCH_RB_TREE::erase(iterator first, iterator last)
{
    if (first == begin() && last == end())
        clear();
    else
        while (first != last)
            erase(first++);
}
WCH_RB_TEMPLATE typename WCH_RB_TREE::iterator WCH_RB_TREE::find(const K& key)
{
    _Link_type x = _M_begin();
    _Link_type y = _M_end();
    while (x != 0)
        if (!_M_impl._M_key_compare(_S_key(x), key))
            y = x, x = _S_left(x);
        else
            x = _S_right(x);
    iterator j = iterator(y);
    return (j == end() || _M_impl._M_key_compare(key, _S_key(j._M_node))) ? end() : j;
}
WCH_RB_TEMPLATE typename WCH_RB_TREE::iterator WCH_RB_TREE::lower_bound(const K& key)
{
    _Link_type x = _M_begin();
    _Link_type y = _M_end();
    while (x != 0)
        if (!_M_impl._M_key_compare(_S_key(x), key))
            y = x, x = _S_left(x);
        else
            x = _S_right(x);
    return iterator(y);
}
WCH_RB_TEMPLATE typename WCH_RB_TREE::iterator WCH_RB_TREE::upper_bound(const K& key)
{
    _Link_type x = _M_begin();
    _Link_type y = _M_end();
    while (x != 0)
        if (_M_impl._M_key_compare(key, _S_key(x)))
            y = x, x = _S_left(x);
        else
            x = _S_right(x);
    return iterator(y);
}
WCH_RB_TEMPLATE pair<typename WCH_RB_TREE::iterator, typename WCH_RB_TREE::iterator>
WCH_RB_TREE::equal_range(const K& key)
{
    return pair<iterator, iterator>(lower_bound(key), upper_bound(key));
}
#undef WCH_RB_TEMPLATE
#undef WCH_RB_TREE

template<class K, class T, class C = less<K>, class A = allocator<pair<const K, T> > > class map {
public:
    typedef pair<const K, T> value_type;
private:
    typedef _Rb_tree<K, value_type, _Select1st<value_type>, C, A> _Rep_type;
    _Rep_type _M_t;
public:
    typedef typename _Rep_type::iterator iterator;
    typedef typename _Rep_type::const_iterator const_iterator;
    map() : _M_t() {}
    iterator begin() { return _M_t.begin(); }
    iterator end() { return _M_t.end(); }
    T& operator[](const K& key)
    {
        iterator i = lower_bound(key);
        if (i == end() || C()(key, (*i).first))
            i = insert(i, value_type(key, T()));
        return (*i).second;
    }
    iterator insert(iterator position, const value_type& value) { return _M_t._M_insert_unique(position, value); }
    unsigned long erase(const K& key) { return _M_t.erase(key); }
    void clear() { _M_t.clear(); }
    iterator find(const K& key) { return _M_t.find(key); }
    iterator lower_bound(const K& key) { return _M_t.lower_bound(key); }
};
}
#endif
#endif
