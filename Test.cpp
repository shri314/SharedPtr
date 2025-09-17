#include "SharedPtr.hpp"

#include <iostream>
#include <tuple>

static int c;
static int d;

void
RESET()
{
    c = 0;
    d = 0;
}

struct A
{
    A()
    {
        std::cout << " A::A()\n";
        ++c;
    }

    A(A&&) = delete;
    A(const A&) = delete;
    A& operator=(A&&) = delete;
    A& operator=(const A&) = delete;

    ~A()
    {
        ++d;

        std::cout << " A::~A()\n";
    }

    A& operator=(int x)
    {
        m_x = x;

        return *this;
    }

    bool operator==(int x) const
    {
        return m_x == x;
    }

    bool operator!=(int x) const
    {
        return m_x != x;
    }

    friend std::ostream& operator<<(std::ostream& os, const A& rhs)
    {
        return os << " {m_x = " << rhs.m_x << "}";
    }

private:
    int m_x{};
};

struct R
{
    R(const char* x)
    {
        std::cout << "-----------------------------------------------------\n";
        std::cout << " " << x << "\n";
        std::cout << "-----------------------------------------------------\n";

        assert(c == d);
        assert(c == 0);
    }

    bool
    operator==(const std::pair<int, int>& p) const
    {
        return c == p.first
            && d == p.second;
    }

    ~R()
    {
        std::cout << "-----------------------------------------------------\n";
        assert(c == d);
        RESET();
        std::cout << "\n";
    }
};

int main()
{
    {
        R r("default");

        {
            SharedPtr<A> x;

            assert(r == std::pair(0, 0));
            assert(x.use_count() == 0);
            assert(!x);
        }

        assert(r == std::pair(0, 0));
    }

    {
        R r("simple");

        {
            SharedPtr<A> x(new A);

            assert(r == std::pair(1, 0));
            assert(x);

            *x = 10;

            assert(x.use_count() == 1);
            assert(*x == 10);
        }

        assert(r == std::pair(1, 1));
    }

    {
        R r("construct -> copy construct");

        {
            SharedPtr<A> x(new A);

            assert(r == std::pair(1, 0));
            assert(x);

            *x = 10;

            assert(x.use_count() == 1);
            assert(*x == 10);

            {
                SharedPtr<A> y(x);

                assert(r == std::pair(1, 0));
                assert(y);

                assert(y.use_count() == 2);
                assert(x.use_count() == 2);
                assert(*x == 10);
                assert(*y == 10);

                *y = 20;

                assert(*x == 20);
                assert(*y == 20);
            }

            assert(r == std::pair(1, 0));
            assert(x);
            assert(x.use_count() == 1);
            assert(*x == 20);
        }

        assert(r == std::pair(1, 1));
    }

    {
        R r("construct -> [default + copy assign]");

        {
            SharedPtr<A> x(new A);

            assert(r == std::pair(1, 0));
            assert(x);

            *x = 10;

            assert(x.use_count() == 1);
            assert(*x == 10);

            {
                SharedPtr<A> y;

                assert(r == std::pair(1, 0));
                assert(!y);

                assert(y.use_count() == 0);
                assert(x.use_count() == 1);
                assert(*x == 10);

                y = x;

                assert(r == std::pair(1, 0));
                assert(y);
                assert(x);
                assert(y.use_count() == 2);
                assert(x.use_count() == 2);
                assert(*x == 10);
                assert(*y == 10);

                *y = 20;

                assert(*x == 20);
                assert(*y == 20);
            }
        }

        assert(r == std::pair(1, 1));
    }

    {
        R r("construct -> [construct + copy reassign]");

        {
            SharedPtr<A> x(new A);

            assert(r == std::pair(1, 0));
            assert(x);

            *x = 10;

            assert(x.use_count() == 1);
            assert(*x == 10);

            {
                SharedPtr<A> y(new A);

                assert(r == std::pair(2, 0));
                assert(y);

                *y = 15;

                assert(y.use_count() == 1);
                assert(x.use_count() == 1);
                assert(*x == 10);
                assert(*y == 15);

                y = x;

                assert(r == std::pair(2, 1));
                assert(y);
                assert(x);
                assert(y.use_count() == 2);
                assert(x.use_count() == 2);
                assert(*x == 10);
                assert(*y == 10);

                *y = 20;

                assert(*x == 20);
                assert(*y == 20);
            }

            assert(r == std::pair(2, 1));
            assert(x);
            assert(x.use_count() == 1);
            assert(*x == 20);
        }

        assert(r == std::pair(2, 2));
    }
}
