#pragma once
#include <utility>
#include <atomic>
#include <cstddef>
#include <cassert>

template<class T>
class SharedPtr
{
public:
    SharedPtr() = default;

    SharedPtr(std::nullptr_t)
        : SharedPtr()
    {
    }

    SharedPtr(T* ptr)
        : SharedPtr(ptr, nullptr)
    {
        m_count_ptr = new std::atomic<size_t>();
        *m_count_ptr = 1;
    }

    SharedPtr(const SharedPtr& rhs)
        : SharedPtr(rhs.m_ptr, rhs.m_count_ptr)
    {
        if (m_ptr)
        {
            m_count_ptr->fetch_add(1);
        }
    }

    SharedPtr(SharedPtr&& rhs)
        : m_ptr(std::exchange(rhs.m_ptr, nullptr))
        , m_count_ptr(std::exchange(rhs.m_count_ptr, nullptr))
    {
    }

    friend void swap(SharedPtr& lhs, SharedPtr& rhs)
    {
        using std::swap;

        swap(lhs.m_ptr, rhs.m_ptr);
        swap(lhs.m_count_ptr, rhs.m_count_ptr);
    }

    explicit
    operator bool() const
    {
        return m_ptr != nullptr;
    }

    bool operator!() const
    {
        return m_ptr == nullptr;
    }

    friend bool operator==(const SharedPtr& lhs, const SharedPtr& rhs)
    {
        return lhs.m_ptr == rhs.m_ptr;
    }

    friend bool operator==(const SharedPtr& lhs, std::nullptr_t)
    {
        return lhs.m_ptr == nullptr;
    }

    friend bool operator==(std::nullptr_t, const SharedPtr& lhs)
    {
        return lhs.m_ptr == nullptr;
    }

    friend bool operator==(const SharedPtr& lhs, void* p)
    {
        return lhs.m_ptr == p;
    }

    friend bool operator==(void* p, const SharedPtr& lhs)
    {
        return lhs.m_ptr == p;
    }

    T* operator->() const
    {
        assert(m_ptr);

        return m_ptr;
    }

    T& operator*() const
    {
        assert(m_ptr);

        return *m_ptr;
    }

    SharedPtr& operator=(const SharedPtr& rhs)
    {
        SharedPtr tmp(rhs);
        swap(*this, tmp);

        return *this;
    }

    SharedPtr& operator=(SharedPtr&& rhs)
    {
        SharedPtr tmp(std::move(rhs));
        swap(*this, tmp);

        return *this;
    }

    size_t use_count() const
    {
        if (m_count_ptr)
        {
            return m_count_ptr->load();
        }

        return 0u;
    }

    void reset()
    {
        SharedPtr tmp;
        swap(*this, tmp);
    }

    ~SharedPtr()
    {
        if (!m_count_ptr)
        {
            delete m_ptr;
            return;
        }

        if (m_count_ptr->fetch_sub(1) == 1u)
        {
            delete m_count_ptr;
            delete m_ptr;
        }
    }

private:
    explicit SharedPtr(T* ptr, std::atomic<size_t>* count_ptr)
        : m_ptr(ptr)
        , m_count_ptr(count_ptr)
    {
    }

private:
    std::atomic<size_t>* m_count_ptr = nullptr;
    T* m_ptr{};
};
