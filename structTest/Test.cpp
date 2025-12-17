#include <stdio.h>
// #include <stdlib.h>

struct Test
{
    int a;
    int b;
//public:
    int add(int x, int y) {
        return x + y;
    };
};


int main()
{
    Test t;
    t.a = 10;
    t.b = 20;

    int c = t.add(-100, -200);
    printf("%d\n", c);
    printf("%d\n", t.add(t.a,t.b));
    return 0;
}

