/*
 * Containers of the iPad SceneNodeManager
 *
 * iPad 1.0.0 links Apple's libstdc++ (GCC 4.2). This header restates the parts
 * of its <vector> and <map> that SceneNodeManager.cpp instantiates, with the
 * library's names and statement order; the instances are the rows between
 * 0x9c370 and 0x9ce28. Android uses STLport and does not include it.
 */
#ifndef WCH_WORLD_SCENE_NODE_MANAGER_CONTAINERS_H
#define WCH_WORLD_SCENE_NODE_MANAGER_CONTAINERS_H
#if defined(__APPLE__)
typedef __SIZE_TYPE__ size_t;
extern "C" void* memmove(void*, const void*, size_t);
void* operator new(size_t);
void operator delete(void*) throw();

namespace std {
typedef __SIZE_TYPE__ size_t;
typedef __PTRDIFF_TYPE__ ptrdiff_t;
void __throw_bad_alloc() __attribute__((__noreturn__));
void __throw_length_error(const char*) __attribute__((__noreturn__));
struct random_access_iterator_tag {};
struct __true_type {};
struct __false_type {};
}

namespace __gnu_cxx {
using std::size_t;
using std::ptrdiff_t;

template<typename _Tp> class new_allocator {
public:
    typedef size_t size_type;
    typedef _Tp* pointer;
    typedef const _Tp& const_reference;
    new_allocator() throw() {}
    new_allocator(const new_allocator&) throw() {}
    template<typename _Tp1> new_allocator(const new_allocator<_Tp1>&) throw() {}
    ~new_allocator() throw() {}
    pointer allocate(size_type __n, const void* = 0)
    {
        if (__builtin_expect(__n > this->max_size(), false))
            std::__throw_bad_alloc();
        return static_cast<_Tp*>(::operator new(__n * sizeof(_Tp)));
    }
    void deallocate(pointer __p, size_type) { ::operator delete(__p); }
    size_type max_size() const throw() { return size_t(-1) / sizeof(_Tp); }
    void construct(pointer __p, const _Tp& __val)
    {
        // The library's placement new is throw(), so the compiler tests the address.
        if (__p != 0)
            ::new(__p) _Tp(__val);
    }
    void destroy(pointer __p) { __p->~_Tp(); }
};

template<typename _Iterator, typename _Container> class __normal_iterator;
template<typename _Tp> struct __iterator_value;
template<typename _Tp> struct __iterator_value<_Tp*> { typedef _Tp type; };

template<typename _Iterator, typename _Container>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    typedef ptrdiff_t difference_type;
    typedef typename __iterator_value<_Iterator>::type value_type;
    typedef value_type& reference;
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator& __i) : _M_current(__i) {}
    reference operator*() const { return *_M_current; }
    __normal_iterator& operator++() { ++_M_current; return *this; }
    __normal_iterator operator+(const difference_type& __n) const
    {
        _Iterator __current = _M_current; // named: sets the operand order of the addition
        __current += __n;
        return __normal_iterator(__current);
    }
    __normal_iterator operator-(const difference_type& __n) const { return __normal_iterator(_M_current - __n); }
    const _Iterator& base() const { return _M_current; }
};
template<typename _Iterator, typename _Container>
inline bool operator==(const __normal_iterator<_Iterator, _Container>& __lhs, const __normal_iterator<_Iterator, _Container>& __rhs)
{ return __lhs.base() == __rhs.base(); }
template<typename _Iterator, typename _Container>
inline bool operator!=(const __normal_iterator<_Iterator, _Container>& __lhs, const __normal_iterator<_Iterator, _Container>& __rhs)
{ return __lhs.base() != __rhs.base(); }
template<typename _Iterator, typename _Container>
inline ptrdiff_t operator-(const __normal_iterator<_Iterator, _Container>& __lhs, const __normal_iterator<_Iterator, _Container>& __rhs)
{ return __lhs.base() - __rhs.base(); }
}

namespace std {
using __gnu_cxx::__normal_iterator;
template<typename _Tp> class allocator : public __gnu_cxx::new_allocator<_Tp> {
public:
    template<typename _Tp1> struct rebind { typedef allocator<_Tp1> other; };
    allocator() throw() {}
    allocator(const allocator& __a) throw() : __gnu_cxx::new_allocator<_Tp>(__a) {}
    template<typename _Tp1> allocator(const allocator<_Tp1>&) throw() {}
    ~allocator() throw() {}
};

template<typename _Tp> inline const _Tp& max(const _Tp& __a, const _Tp& __b)
{
    if (__a < __b)
        return __b;
    return __a;
}

template<bool, typename> struct __copy {
    template<typename _Tp> static _Tp* copy(const _Tp* __first, const _Tp* __last, _Tp* __result)
    {
        memmove(__result, __first, sizeof(_Tp) * (__last - __first));
        return __result + (__last - __first);
    }
};
template<typename _II, typename _OI> inline _OI __copy_aux(_II __first, _II __last, _OI __result)
{ return std::__copy<true, random_access_iterator_tag>::copy(__first, __last, __result); }

template<bool, bool> struct __copy_normal {
    template<typename _II, typename _OI> static _OI __copy_n(_II __first, _II __last, _OI __result)
    { return std::__copy_aux(__first, __last, __result); }
};
template<> struct __copy_normal<true, false> {
    template<typename _II, typename _OI> static _OI __copy_n(_II __first, _II __last, _OI __result)
    { return std::__copy_aux(__first.base(), __last.base(), __result); }
};
template<typename _Tp> struct __is_normal_iterator { enum { __value = 0 }; };
template<typename _Iterator, typename _Container>
struct __is_normal_iterator<__normal_iterator<_Iterator, _Container> > { enum { __value = 1 }; };
template<typename _II, typename _OI> inline _OI copy(_II __first, _II __last, _OI __result)
{
    const bool __in = __is_normal_iterator<_II>::__value;
    const bool __out = __is_normal_iterator<_OI>::__value;
    return std::__copy_normal<__in, __out>::__copy_n(__first, __last, __result);
}

template<bool, typename> struct __copy_backward {
    // Inlined into its callers in retail (0x9c5c4, 0x9c5f4).
    template<typename _Tp> static inline __attribute__((always_inline)) _Tp* __copy_b(const _Tp* __first, const _Tp* __last, _Tp* __result)
    {
        const ptrdiff_t _Num = __last - __first;
        memmove(__result - _Num, __first, sizeof(_Tp) * _Num);
        return __result - _Num;
    }
};
template<typename _BI1, typename _BI2> inline __attribute__((always_inline)) _BI2 __copy_backward_aux(_BI1 __first, _BI1 __last, _BI2 __result)
{ return std::__copy_backward<true, random_access_iterator_tag>::__copy_b(__first, __last, __result); }
template<bool, bool> struct __copy_backward_normal {
    template<typename _BI1, typename _BI2> static _BI2 __copy_b_n(_BI1 __first, _BI1 __last, _BI2 __result)
    { return std::__copy_backward_aux(__first, __last, __result); }
};
template<> struct __copy_backward_normal<true, true> {
    template<typename _BI1, typename _BI2> static _BI2 __copy_b_n(_BI1 __first, _BI1 __last, _BI2 __result)
    { return _BI2(std::__copy_backward_aux(__first.base(), __last.base(), __result.base())); }
};
template<typename _BI1, typename _BI2> inline _BI2 copy_backward(_BI1 __first, _BI1 __last, _BI2 __result)
{
    const bool __bi1 = __is_normal_iterator<_BI1>::__value;
    const bool __bi2 = __is_normal_iterator<_BI2>::__value;
    return std::__copy_backward_normal<__bi1, __bi2>::__copy_b_n(__first, __last, __result);
}

template<bool> struct __fill {
    template<typename _ForwardIterator, typename _Tp>
    static void fill(_ForwardIterator __first, _ForwardIterator __last, const _Tp& __value)
    {
        const _Tp __tmp = __value;
        for (; __first != __last; ++__first)
            *__first = __tmp;
    }
};
template<typename _ForwardIterator, typename _Tp>
void fill(_ForwardIterator __first, _ForwardIterator __last, const _Tp& __value)
{ std::__fill<true>::fill(__first, __last, __value); }

template<bool> struct __fill_n {
    template<typename _OutputIterator, typename _Size, typename _Tp>
    static _OutputIterator fill_n(_OutputIterator __first, _Size __n, const _Tp& __value)
    {
        const _Tp __tmp = __value;
        for (; __n > 0; --__n, ++__first)
            *__first = __tmp;
        return __first;
    }
};
template<typename _OutputIterator, typename _Size, typename _Tp>
_OutputIterator fill_n(_OutputIterator __first, _Size __n, const _Tp& __value)
{ return std::__fill_n<true>::fill_n(__first, __n, __value); }

template<typename _InputIterator, typename _ForwardIterator>
inline _ForwardIterator __uninitialized_copy_aux(_InputIterator __first, _InputIterator __last, _ForwardIterator __result, __true_type)
{ return std::copy(__first, __last, __result); }
template<typename _InputIterator, typename _ForwardIterator>
inline _ForwardIterator uninitialized_copy(_InputIterator __first, _InputIterator __last, _ForwardIterator __result)
{ return std::__uninitialized_copy_aux(__first, __last, __result, __true_type()); }
template<typename _InputIterator, typename _ForwardIterator, typename _Tp>
inline _ForwardIterator __uninitialized_copy_a(_InputIterator __first, _InputIterator __last, _ForwardIterator __result, allocator<_Tp>)
{ return std::uninitialized_copy(__first, __last, __result); }
template<typename _ForwardIterator, typename _Size, typename _Tp>
inline void __uninitialized_fill_n_aux(_ForwardIterator __first, _Size __n, const _Tp& __x, __true_type)
{ std::fill_n(__first, __n, __x); }
template<typename _ForwardIterator, typename _Size, typename _Tp>
inline void uninitialized_fill_n(_ForwardIterator __first, _Size __n, const _Tp& __x)
{ std::__uninitialized_fill_n_aux(__first, __n, __x, __true_type()); }
template<typename _ForwardIterator, typename _Size, typename _Tp, typename _Tp2>
inline void __uninitialized_fill_n_a(_ForwardIterator __first, _Size __n, const _Tp& __x, allocator<_Tp2>)
{ std::uninitialized_fill_n(__first, __n, __x); }

template<typename _Tp, typename _Alloc> struct _Vector_base {
    typedef _Alloc allocator_type;
    struct _Vector_impl : public _Alloc {
        _Tp* _M_start;
        _Tp* _M_finish;
        _Tp* _M_end_of_storage;
        _Vector_impl(_Alloc const& __a) : _Alloc(__a), _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
    };
    _Alloc& _M_get_Tp_allocator() { return *static_cast<_Alloc*>(&this->_M_impl); }
    const _Alloc& _M_get_Tp_allocator() const { return *static_cast<const _Alloc*>(&this->_M_impl); }
    allocator_type get_allocator() const { return _M_get_Tp_allocator(); }
    _Vector_base(const allocator_type& __a) : _M_impl(__a) {}
    ~_Vector_base() { _M_deallocate(this->_M_impl._M_start, this->_M_impl._M_end_of_storage - this->_M_impl._M_start); }
    _Vector_impl _M_impl;
    _Tp* _M_allocate(size_t __n) { return _M_impl.allocate(__n); }
    void _M_deallocate(_Tp* __p, size_t __n)
    {
        if (__p)
            _M_impl.deallocate(__p, __n);
    }
};

template<typename _Tp, typename _Alloc = std::allocator<_Tp> >
class vector : protected _Vector_base<_Tp, _Alloc> {
    typedef _Vector_base<_Tp, _Alloc> _Base;
public:
    typedef _Tp value_type;
    typedef _Tp* pointer;
    typedef _Tp& reference;
    typedef const _Tp& const_reference;
    typedef __gnu_cxx::__normal_iterator<pointer, vector> iterator;
    typedef size_t size_type;
    typedef _Alloc allocator_type;
protected:
    using _Base::_M_allocate;
    using _Base::_M_deallocate;
    using _Base::_M_impl;
    using _Base::_M_get_Tp_allocator;
public:
    explicit vector(const allocator_type& __a = allocator_type()) : _Base(__a) {}
    ~vector() {}
    iterator begin() { return iterator(this->_M_impl._M_start); }
    iterator end() { return iterator(this->_M_impl._M_finish); }
    size_type size() const { return size_type(this->_M_impl._M_finish - this->_M_impl._M_start); }
    size_type max_size() const { return _M_get_Tp_allocator().max_size(); }
    void resize(size_type __new_size, value_type __x = value_type())
    {
        if (__new_size < size())
            _M_erase_at_end(this->_M_impl._M_start + __new_size);
        else
            insert(end(), __new_size - size(), __x);
    }
    reference operator[](size_type __n) { return *(this->_M_impl._M_start + __n); }
    const_reference operator[](size_type __n) const { return *(this->_M_impl._M_start + __n); }
    void push_back(const value_type& __x)
    {
        if (this->_M_impl._M_finish != this->_M_impl._M_end_of_storage) {
            this->_M_impl.construct(this->_M_impl._M_finish, __x);
            ++this->_M_impl._M_finish;
        } else
            _M_insert_aux(end(), __x);
    }
    void insert(iterator __position, size_type __n, const value_type& __x) { _M_fill_insert(__position, __n, __x); }
    void clear() { _M_erase_at_end(this->_M_impl._M_start); }
protected:
    void _M_erase_at_end(pointer __pos) { this->_M_impl._M_finish = __pos; }
    void _M_fill_insert(iterator __position, size_type __n, const value_type& __x);
    void _M_insert_aux(iterator __position, const value_type& __x);
};

template<typename _Tp, typename _Alloc>
void vector<_Tp, _Alloc>::_M_insert_aux(iterator __position, const _Tp& __x)
{
    if (this->_M_impl._M_finish != this->_M_impl._M_end_of_storage) {
        this->_M_impl.construct(this->_M_impl._M_finish, *(this->_M_impl._M_finish - 1));
        ++this->_M_impl._M_finish;
        _Tp __x_copy = __x;
        std::copy_backward(__position, iterator(this->_M_impl._M_finish - 2), iterator(this->_M_impl._M_finish - 1));
        *__position = __x_copy;
    } else {
        const size_type __old_size = size();
        if (__old_size == this->max_size())
            __throw_length_error("vector::_M_insert_aux");
        size_type __len = __old_size != 0 ? 2 * __old_size : 1;
        if (__len < __old_size)
            __len = this->max_size();
        pointer __new_start(this->_M_allocate(__len));
        pointer __new_finish(__new_start);
        __new_finish = std::__uninitialized_copy_a(iterator(this->_M_impl._M_start), __position, __new_start, _M_get_Tp_allocator());
        this->_M_impl.construct(__new_finish, __x);
        ++__new_finish;
        __new_finish = std::__uninitialized_copy_a(__position, iterator(this->_M_impl._M_finish), __new_finish, _M_get_Tp_allocator());
        _M_deallocate(this->_M_impl._M_start, this->_M_impl._M_end_of_storage - this->_M_impl._M_start);
        this->_M_impl._M_start = __new_start;
        this->_M_impl._M_finish = __new_finish;
        this->_M_impl._M_end_of_storage = __new_start + __len;
    }
}

template<typename _Tp, typename _Alloc>
void vector<_Tp, _Alloc>::_M_fill_insert(iterator __position, size_type __n, const value_type& __x)
{
    if (__n != 0) {
        if (size_type(this->_M_impl._M_end_of_storage - this->_M_impl._M_finish) >= __n) {
            value_type __x_copy = __x;
            const size_type __elems_after = end() - __position;
            pointer __old_finish(this->_M_impl._M_finish);
            if (__elems_after > __n) {
                std::__uninitialized_copy_a(this->_M_impl._M_finish - __n, this->_M_impl._M_finish, this->_M_impl._M_finish, _M_get_Tp_allocator());
                this->_M_impl._M_finish += __n;
                std::copy_backward(__position, iterator(__old_finish - __n), iterator(__old_finish));
                std::fill(__position, __position + __n, __x_copy);
            } else {
                std::__uninitialized_fill_n_a(this->_M_impl._M_finish, __n - __elems_after, __x_copy, _M_get_Tp_allocator());
                this->_M_impl._M_finish += __n - __elems_after;
                std::__uninitialized_copy_a(__position, iterator(__old_finish), this->_M_impl._M_finish, _M_get_Tp_allocator());
                this->_M_impl._M_finish += __elems_after;
                std::fill(__position, iterator(__old_finish), __x_copy);
            }
        } else {
            const size_type __old_size = size();
            if (this->max_size() - __old_size < __n)
                __throw_length_error("vector::_M_fill_insert");
            size_type __len = __old_size + std::max(__old_size, __n);
            if (__len < __old_size)
                __len = this->max_size();
            pointer __new_start(this->_M_allocate(__len));
            pointer __new_finish(__new_start);
            __new_finish = std::__uninitialized_copy_a(iterator(this->_M_impl._M_start), __position, __new_start, _M_get_Tp_allocator());
            std::__uninitialized_fill_n_a(__new_finish, __n, __x, _M_get_Tp_allocator());
            __new_finish += __n;
            __new_finish = std::__uninitialized_copy_a(__position, iterator(this->_M_impl._M_finish), __new_finish, _M_get_Tp_allocator());
            _M_deallocate(this->_M_impl._M_start, this->_M_impl._M_end_of_storage - this->_M_impl._M_start);
            this->_M_impl._M_start = __new_start;
            this->_M_impl._M_finish = __new_finish;
            this->_M_impl._M_end_of_storage = __new_start + __len;
        }
    }
}

template<typename _T1, typename _T2> struct pair {
    typedef _T1 first_type;
    typedef _T2 second_type;
    _T1 first;
    _T2 second;
    pair() : first(), second() {}
    pair(const _T1& __a, const _T2& __b) : first(__a), second(__b) {}
};
template<typename _Tp> struct less {
    bool operator()(const _Tp& __x, const _Tp& __y) const { return __x < __y; }
};
template<typename _Pair> struct _Select1st {
    typename _Pair::first_type& operator()(_Pair& __x) const { return __x.first; }
    const typename _Pair::first_type& operator()(const _Pair& __x) const { return __x.first; }
};

enum _Rb_tree_color { _S_red = false, _S_black = true };
struct _Rb_tree_node_base {
    typedef _Rb_tree_node_base* _Base_ptr;
    typedef const _Rb_tree_node_base* _Const_Base_ptr;
    _Rb_tree_color _M_color;
    _Base_ptr _M_parent;
    _Base_ptr _M_left;
    _Base_ptr _M_right;
};
template<typename _Val> struct _Rb_tree_node : public _Rb_tree_node_base {
    typedef _Rb_tree_node<_Val>* _Link_type;
    _Val _M_value_field;
};
_Rb_tree_node_base* _Rb_tree_increment(_Rb_tree_node_base* __x);
const _Rb_tree_node_base* _Rb_tree_increment(const _Rb_tree_node_base* __x);
_Rb_tree_node_base* _Rb_tree_decrement(_Rb_tree_node_base* __x);
const _Rb_tree_node_base* _Rb_tree_decrement(const _Rb_tree_node_base* __x);
void _Rb_tree_insert_and_rebalance(const bool __insert_left, _Rb_tree_node_base* __x, _Rb_tree_node_base* __p, _Rb_tree_node_base& __header) throw();

template<typename _Tp> struct _Rb_tree_iterator {
    typedef _Tp& reference;
    typedef _Tp* pointer;
    typedef _Rb_tree_iterator<_Tp> _Self;
    typedef _Rb_tree_node_base::_Base_ptr _Base_ptr;
    typedef _Rb_tree_node<_Tp>* _Link_type;
    _Rb_tree_iterator() : _M_node() {}
    explicit _Rb_tree_iterator(_Link_type __x) : _M_node(__x) {}
    reference operator*() const { return static_cast<_Link_type>(_M_node)->_M_value_field; }
    pointer operator->() const { return &static_cast<_Link_type>(_M_node)->_M_value_field; }
    _Self& operator++() { _M_node = _Rb_tree_increment(_M_node); return *this; }
    _Self& operator--() { _M_node = _Rb_tree_decrement(_M_node); return *this; }
    bool operator==(const _Self& __x) const { return _M_node == __x._M_node; }
    bool operator!=(const _Self& __x) const { return _M_node != __x._M_node; }
    _Base_ptr _M_node;
};
template<typename _Tp> struct _Rb_tree_const_iterator {
    typedef const _Tp& reference;
    typedef const _Tp* pointer;
    typedef _Rb_tree_iterator<_Tp> iterator;
    typedef _Rb_tree_const_iterator<_Tp> _Self;
    typedef _Rb_tree_node_base::_Const_Base_ptr _Base_ptr;
    typedef const _Rb_tree_node<_Tp>* _Link_type;
    _Rb_tree_const_iterator() : _M_node() {}
    explicit _Rb_tree_const_iterator(_Link_type __x) : _M_node(__x) {}
    _Rb_tree_const_iterator(const iterator& __it) : _M_node(__it._M_node) {}
    reference operator*() const { return static_cast<_Link_type>(_M_node)->_M_value_field; }
    pointer operator->() const { return &static_cast<_Link_type>(_M_node)->_M_value_field; }
    bool operator==(const _Self& __x) const { return _M_node == __x._M_node; }
    bool operator!=(const _Self& __x) const { return _M_node != __x._M_node; }
    _Base_ptr _M_node;
};

template<typename _Key, typename _Val, typename _KeyOfValue, typename _Compare, typename _Alloc = allocator<_Val> >
class _Rb_tree {
    typedef typename _Alloc::template rebind<_Rb_tree_node<_Val> >::other _Node_allocator;
protected:
    typedef _Rb_tree_node_base* _Base_ptr;
    typedef const _Rb_tree_node_base* _Const_Base_ptr;
    typedef _Rb_tree_node<_Val> _Rb_tree_node;
public:
    typedef _Key key_type;
    typedef _Val value_type;
    typedef const value_type& const_reference;
    typedef _Rb_tree_node* _Link_type;
    typedef const _Rb_tree_node* _Const_Link_type;
    typedef size_t size_type;
    typedef _Alloc allocator_type;
    allocator_type get_allocator() const { return *static_cast<const _Node_allocator*>(&this->_M_impl); }
protected:
    _Rb_tree_node* _M_get_node() { return _M_impl._Node_allocator::allocate(1); }
    void _M_put_node(_Rb_tree_node* __p) { _M_impl._Node_allocator::deallocate(__p, 1); }
    _Link_type _M_create_node(const value_type& __x)
    {
        _Link_type __tmp = _M_get_node();
        get_allocator().construct(&__tmp->_M_value_field, __x);
        return __tmp;
    }
    void destroy_node(_Link_type __p)
    {
        get_allocator().destroy(&__p->_M_value_field);
        _M_put_node(__p);
    }
    template<typename _Key_compare, bool _Is_pod_comparator>
    struct _Rb_tree_impl : public _Node_allocator {
        _Key_compare _M_key_compare;
        _Rb_tree_node_base _M_header;
        size_type _M_node_count;
        _Rb_tree_impl(const _Node_allocator& __a = _Node_allocator(), const _Key_compare& __comp = _Key_compare())
            : _Node_allocator(__a), _M_key_compare(__comp), _M_header(), _M_node_count(0)
        {
            this->_M_header._M_color = _S_red;
            this->_M_header._M_parent = 0;
            this->_M_header._M_left = &this->_M_header;
            this->_M_header._M_right = &this->_M_header;
        }
    };
    _Rb_tree_impl<_Compare, false> _M_impl;
    _Base_ptr& _M_root() { return this->_M_impl._M_header._M_parent; }
    _Base_ptr& _M_leftmost() { return this->_M_impl._M_header._M_left; }
    _Base_ptr& _M_rightmost() { return this->_M_impl._M_header._M_right; }
    _Link_type _M_begin() { return static_cast<_Link_type>(this->_M_impl._M_header._M_parent); }
    _Const_Link_type _M_begin() const { return static_cast<_Const_Link_type>(this->_M_impl._M_header._M_parent); }
    _Link_type _M_end() { return static_cast<_Link_type>(&this->_M_impl._M_header); }
    _Const_Link_type _M_end() const { return static_cast<_Const_Link_type>(&this->_M_impl._M_header); }
    static const_reference _S_value(_Const_Link_type __x) { return __x->_M_value_field; }
    static const _Key& _S_key(_Const_Link_type __x) { return _KeyOfValue()(_S_value(__x)); }
    static _Link_type _S_left(_Base_ptr __x) { return static_cast<_Link_type>(__x->_M_left); }
    static _Const_Link_type _S_left(_Const_Base_ptr __x) { return static_cast<_Const_Link_type>(__x->_M_left); }
    static _Link_type _S_right(_Base_ptr __x) { return static_cast<_Link_type>(__x->_M_right); }
    static _Const_Link_type _S_right(_Const_Base_ptr __x) { return static_cast<_Const_Link_type>(__x->_M_right); }
    static const_reference _S_value(_Const_Base_ptr __x) { return static_cast<_Const_Link_type>(__x)->_M_value_field; }
    static const _Key& _S_key(_Const_Base_ptr __x) { return _KeyOfValue()(_S_value(__x)); }
public:
    typedef _Rb_tree_iterator<value_type> iterator;
    typedef _Rb_tree_const_iterator<value_type> const_iterator;
private:
    iterator _M_insert(_Base_ptr __x, _Base_ptr __y, const value_type& __v);
    void _M_erase(_Link_type __x);
public:
    _Rb_tree() {}
    _Rb_tree(const _Compare& __comp, const allocator_type& __a) : _M_impl(__a, __comp) {}
    ~_Rb_tree() { _M_erase(_M_begin()); }
    iterator begin() { return iterator(static_cast<_Link_type>(this->_M_impl._M_header._M_left)); }
    iterator end() { return iterator(static_cast<_Link_type>(&this->_M_impl._M_header)); }
    const_iterator end() const { return const_iterator(static_cast<_Const_Link_type>(&this->_M_impl._M_header)); }
    size_type size() const { return _M_impl._M_node_count; }
    pair<iterator, bool> _M_insert_unique(const value_type& __v);
    iterator _M_insert_unique(iterator __position, const value_type& __v);
    void clear()
    {
        _M_erase(_M_begin());
        _M_leftmost() = _M_end();
        _M_root() = 0;
        _M_rightmost() = _M_end();
        _M_impl._M_node_count = 0;
    }
    const_iterator find(const key_type& __k) const;
    iterator lower_bound(const key_type& __k);
};

#define WCH_RB_TREE_TEMPLATE template<typename _Key, typename _Val, typename _KeyOfValue, typename _Compare, typename _Alloc>
#define WCH_RB_TREE _Rb_tree<_Key, _Val, _KeyOfValue, _Compare, _Alloc>
WCH_RB_TREE_TEMPLATE typename WCH_RB_TREE::iterator
WCH_RB_TREE::_M_insert(_Base_ptr __x, _Base_ptr __p, const _Val& __v)
{
    // if/else rather than one expression: the assignment order sets the register choice.
    bool __insert_left;
    if (__x != 0 || __p == _M_end()
        || _M_impl._M_key_compare(_KeyOfValue()(__v), _S_key(__p)))
        __insert_left = true;
    else
        __insert_left = false;
    _Link_type __z = _M_create_node(__v);
    _Rb_tree_insert_and_rebalance(__insert_left, __z, __p, this->_M_impl._M_header);
    ++_M_impl._M_node_count;
    return iterator(__z);
}

WCH_RB_TREE_TEMPLATE pair<typename WCH_RB_TREE::iterator, bool>
WCH_RB_TREE::_M_insert_unique(const _Val& __v)
{
    _Link_type __x = _M_begin();
    _Link_type __y = _M_end();
    bool __comp = true;
    while (__x != 0) {
        __y = __x;
        __comp = _M_impl._M_key_compare(_KeyOfValue()(__v), _S_key(__x));
        __x = __comp ? _S_left(__x) : _S_right(__x);
    }
    iterator __j = iterator(__y);
    if (__comp) {
        if (__j == begin())
            return pair<iterator, bool>(_M_insert(__x, __y, __v), true);
        else
            --__j;
    }
    if (_M_impl._M_key_compare(_S_key(__j._M_node), _KeyOfValue()(__v)))
        return pair<iterator, bool>(_M_insert(__x, __y, __v), true);
    return pair<iterator, bool>(__j, false);
}

WCH_RB_TREE_TEMPLATE typename WCH_RB_TREE::iterator
WCH_RB_TREE::_M_insert_unique(iterator __position, const _Val& __v)
{
    if (__position._M_node == _M_end()) {
        if (size() > 0 && _M_impl._M_key_compare(_S_key(_M_rightmost()), _KeyOfValue()(__v)))
            return _M_insert(0, _M_rightmost(), __v);
        else
            return _M_insert_unique(__v).first;
    } else if (_M_impl._M_key_compare(_KeyOfValue()(__v), _S_key(__position._M_node))) {
        iterator __before = __position;
        if (__position._M_node == _M_leftmost())
            return _M_insert(_M_leftmost(), _M_leftmost(), __v);
        else if (_M_impl._M_key_compare(_S_key((--__before)._M_node), _KeyOfValue()(__v))) {
            if (_S_right(__before._M_node) == 0)
                return _M_insert(0, __before._M_node, __v);
            else
                return _M_insert(__position._M_node, __position._M_node, __v);
        } else
            return _M_insert_unique(__v).first;
    } else if (_M_impl._M_key_compare(_S_key(__position._M_node), _KeyOfValue()(__v))) {
        iterator __after = __position;
        if (__position._M_node == _M_rightmost())
            return _M_insert(0, _M_rightmost(), __v);
        else if (_M_impl._M_key_compare(_KeyOfValue()(__v), _S_key((++__after)._M_node))) {
            if (_S_right(__position._M_node) == 0)
                return _M_insert(0, __position._M_node, __v);
            else
                return _M_insert(__after._M_node, __after._M_node, __v);
        } else
            return _M_insert_unique(__v).first;
    } else
        return __position; // Equivalent keys.
}

WCH_RB_TREE_TEMPLATE void WCH_RB_TREE::_M_erase(_Link_type __x)
{
    while (__x != 0) {
        _M_erase(_S_right(__x));
        _Link_type __y = _S_left(__x);
        destroy_node(__x);
        __x = __y;
    }
}

WCH_RB_TREE_TEMPLATE typename WCH_RB_TREE::const_iterator WCH_RB_TREE::find(const _Key& __k) const
{
    _Const_Link_type __x = _M_begin();
    _Const_Link_type __y = _M_end();
    while (__x != 0)
        if (!_M_impl._M_key_compare(_S_key(__x), __k))
            __y = __x, __x = _S_left(__x);
        else
            __x = _S_right(__x);
    const_iterator __j = const_iterator(__y);
    return (__j == end() || _M_impl._M_key_compare(__k, _S_key(__j._M_node))) ? end() : __j;
}

WCH_RB_TREE_TEMPLATE typename WCH_RB_TREE::iterator WCH_RB_TREE::lower_bound(const _Key& __k)
{
    _Link_type __x = _M_begin();
    _Link_type __y = _M_end();
    while (__x != 0)
        if (!_M_impl._M_key_compare(_S_key(__x), __k))
            __y = __x, __x = _S_left(__x);
        else
            __x = _S_right(__x);
    return iterator(__y);
}
#undef WCH_RB_TREE_TEMPLATE
#undef WCH_RB_TREE

template<typename _Key, typename _Tp, typename _Compare = std::less<_Key>, typename _Alloc = std::allocator<std::pair<const _Key, _Tp> > >
class map {
public:
    typedef _Key key_type;
    typedef _Tp mapped_type;
    typedef std::pair<const _Key, _Tp> value_type;
    typedef _Compare key_compare;
    typedef _Alloc allocator_type;
private:
    typedef _Rb_tree<key_type, value_type, _Select1st<value_type>, key_compare, _Alloc> _Rep_type;
    _Rep_type _M_t;
public:
    typedef typename _Rep_type::iterator iterator;
    typedef typename _Rep_type::const_iterator const_iterator;
    map() : _M_t(_Compare(), allocator_type()) {}
    const_iterator end() const { return _M_t.end(); }
    iterator end() { return _M_t.end(); }
    key_compare key_comp() const { return key_compare(); }
    mapped_type& operator[](const key_type& __k)
    {
        iterator __i = lower_bound(__k);
        if (__i == end() || key_comp()(__k, (*__i).first))
            __i = insert(__i, value_type(__k, mapped_type()));
        return (*__i).second;
    }
    iterator insert(iterator position, const value_type& __x) { return _M_t._M_insert_unique(position, __x); }
    void clear() { _M_t.clear(); }
    const_iterator find(const key_type& __x) const { return _M_t.find(__x); }
    iterator lower_bound(const key_type& __x) { return _M_t.lower_bound(__x); }
};
}
#endif
#endif
