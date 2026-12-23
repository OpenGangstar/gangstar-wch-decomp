#ifndef WCH_CORE_IPAD_LIST_H
#define WCH_CORE_IPAD_LIST_H
#if defined(__APPLE__)
void operator delete(void*) throw();
namespace std {
template<class T> class allocator;
template<class T> struct less;
template<class First, class Second> struct pair {
    First first;
    Second second;
};
}
// iPad 1.0.0 links Apple's libstdc++ (GCC 4.2): the registration lists are
// std::list, adapted from stl_list.h/list.tcc (Copyright (C) 2001-2006 Free
// Software Foundation, Inc., GPL with the runtime exception). The node
// hook/unhook/transfer/swap and __throw_bad_alloc come from the system
// library; the members the iPad keeps out of line are noinline here.
void* operator new(unsigned long size);
namespace std {
struct _List_node_base {
    _List_node_base* _M_next;
    _List_node_base* _M_prev;
    static void swap(_List_node_base& x, _List_node_base& y);
    void transfer(_List_node_base* first, _List_node_base* last);
    void hook(_List_node_base* position);
    void unhook();
};
template<class T> struct _List_node : _List_node_base {
    T _M_data;
};
void __throw_bad_alloc() __attribute__((noreturn));
}
namespace __gnu_cxx {
template<class T> class new_allocator {
public:
    __attribute__((noinline)) T* allocate(unsigned long count, const void* = 0)
    {
        if (count > max_size())
            std::__throw_bad_alloc();
        return static_cast<T*>(::operator new(count * sizeof(T)));
    }
    void deallocate(T* pointer, unsigned long) { ::operator delete(pointer); }
    unsigned long max_size() const { return static_cast<unsigned long>(-1) / sizeof(T); }
};
}
namespace std {
template<class T> struct _List_iterator {
    _List_node_base* _M_node;
    _List_iterator() : _M_node() {}
    explicit _List_iterator(_List_node_base* node) : _M_node(node) {}
    T& operator*() const { return static_cast<_List_node<T>*>(_M_node)->_M_data; }
    _List_iterator& operator++() { _M_node = _M_node->_M_next; return *this; }
    bool operator==(const _List_iterator& other) const { return _M_node == other._M_node; }
    bool operator!=(const _List_iterator& other) const { return _M_node != other._M_node; }
};
template<class T, class A> class _List_base {
protected:
    typedef _List_node<T> _Node;
    struct _List_impl : __gnu_cxx::new_allocator<_Node> {
        _List_node_base _M_node;
        _List_impl() : __gnu_cxx::new_allocator<_Node>(), _M_node() {}
    };
    _List_impl _M_impl;
public:
    _List_base() : _M_impl() { _M_init(); }
    ~_List_base() { _M_clear(); }
    __attribute__((noinline)) void _M_clear()
    {
        _Node* current = static_cast<_Node*>(_M_impl._M_node._M_next);
        while (current != &_M_impl._M_node) {
            _Node* node = current;
            current = static_cast<_Node*>(current->_M_next);
            _M_impl.deallocate(node, 1);
        }
    }
    void _M_init()
    {
        _M_impl._M_node._M_next = &_M_impl._M_node;
        _M_impl._M_node._M_prev = &_M_impl._M_node;
    }
};
template<class T, class A = allocator<T> > class list : protected _List_base<T, A> {
    typedef _List_base<T, A> _Base;
    typedef _List_node<T> _Node;
    using _Base::_M_impl;
public:
    typedef _List_iterator<T> iterator;
    list() : _Base() {}
    iterator begin() { return iterator(_M_impl._M_node._M_next); }
    iterator end() { return iterator(&_M_impl._M_node); }
    bool empty() const { return _M_impl._M_node._M_next == &_M_impl._M_node; }
    void swap(list& other) { _List_node_base::swap(_M_impl._M_node, other._M_impl._M_node); }
    __attribute__((noinline)) void push_back(const T& value) { _M_insert(end(), value); }
    __attribute__((noinline)) void remove(const T& value)
    {
        iterator first = begin();
        iterator last = end();
        while (first != last) {
            iterator next = first;
            ++next;
            if (*first == value)
                _M_erase(first);
            first = next;
        }
    }
    __attribute__((noinline)) void splice(iterator position, list&, iterator i)
    {
        iterator j = i;
        ++j;
        if (position == i || position == j)
            return;
        _M_transfer(position, i, j);
    }
    template<class Compare> __attribute__((noinline)) void merge(list& other, Compare compare)
    {
        if (this != &other) {
            iterator first1 = begin();
            iterator last1 = end();
            iterator first2 = other.begin();
            iterator last2 = other.end();
            while (first1 != last1 && first2 != last2)
                if (compare(*first2, *first1)) {
                    iterator next = first2;
                    _M_transfer(first1, first2, ++next);
                    first2 = next;
                } else
                    ++first1;
            if (first2 != last2)
                _M_transfer(last1, first2, last2);
        }
    }
    template<class Compare> __attribute__((noinline)) void sort(Compare compare)
    {
        // Do nothing if the list has length 0 or 1.
        if (_M_impl._M_node._M_next != &_M_impl._M_node &&
            _M_impl._M_node._M_next->_M_next != &_M_impl._M_node) {
            list carry;
            list tmp[64];
            list* fill = &tmp[0];
            list* counter;
            do {
                carry.splice(carry.begin(), *this, begin());
                for (counter = &tmp[0]; counter != fill && !counter->empty(); ++counter) {
                    counter->merge(carry, compare);
                    carry.swap(*counter);
                }
                carry.swap(*counter);
                if (counter == fill)
                    ++fill;
            } while (!empty());
            for (counter = &tmp[1]; counter != fill; ++counter)
                counter->merge(*(counter - 1), compare);
            swap(*(fill - 1));
        }
    }
private:
    _Node* _M_create_node(const T& value)
    {
        _Node* node = _M_impl.allocate(1);
        // The library's placement new is throw(): it tests the address.
        T* data = &node->_M_data;
        if (data != 0)
            *data = value;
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
        _M_impl.deallocate(static_cast<_Node*>(position._M_node), 1);
    }
    void _M_transfer(iterator position, iterator first, iterator last)
    {
        position._M_node->transfer(first._M_node, last._M_node);
    }
    list(const list&);
    list& operator=(const list&);
};
}


// The monitored pointers are a std::map: _Rb_tree adapted from stl_tree.h of
// the same library (same copyright). Only the members Application needs.
namespace std {
enum _Rb_tree_color { _S_red = false, _S_black = true };
struct _Rb_tree_node_base {
    _Rb_tree_color _M_color;
    _Rb_tree_node_base* _M_parent;
    _Rb_tree_node_base* _M_left;
    _Rb_tree_node_base* _M_right;
};
template<class Val> struct _Rb_tree_node : _Rb_tree_node_base {
    Val _M_value_field;
};
template<class Pair> struct _Select1st;
template<class Key, class Val, class KeyOfValue, class Compare, class Alloc> class _Rb_tree {
    typedef _Rb_tree_node<Val> _Node;
    struct _Rb_tree_impl : __gnu_cxx::new_allocator<_Node> {
        Compare _M_key_compare;
        _Rb_tree_node_base _M_header;
        unsigned long _M_node_count;
        _Rb_tree_impl(const Alloc&, const Compare& compare)
            : __gnu_cxx::new_allocator<_Node>(), _M_key_compare(compare), _M_header(), _M_node_count(0)
        {
            _M_header._M_color = _S_red;
            _M_header._M_parent = 0;
            _M_header._M_left = &_M_header;
            _M_header._M_right = &_M_header;
        }
    };
    _Rb_tree_impl _M_impl;
public:
    _Rb_tree(const Compare& compare, const Alloc& alloc) : _M_impl(alloc, compare) {}
    ~_Rb_tree() { _M_erase(static_cast<_Node*>(_M_impl._M_header._M_parent)); }
private:
    __attribute__((noinline)) void _M_erase(_Node* node)
    {
        // Erase without rebalancing.
        while (node != 0) {
            _M_erase(static_cast<_Node*>(node->_M_right));
            _Node* left = static_cast<_Node*>(node->_M_left);
            _M_impl.deallocate(node, 1);
            node = left;
        }
    }
};
template<class Key, class T, class Compare = less<Key>, class Alloc = allocator<pair<const Key, T> > >
class map {
    _Rb_tree<Key, pair<const Key, T>, _Select1st<pair<const Key, T> >, Compare, Alloc> _M_t;
public:
    map() : _M_t(Compare(), Alloc()) {}
};
}
#endif
#endif
