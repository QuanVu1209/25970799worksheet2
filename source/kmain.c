int sum_of_three(int a, int b, int c)
{
    return a + b + c;
}

int multiply_two(int a, int b)
{
    return a * b;
}

int square(int a)
{
    return a * a;
}

int kmain(void)
{
    int result1 = sum_of_three(1, 2, 3);
    int result2 = multiply_two(4, 5);
    int result3 = square(7);

    return result1 + result2 + result3;
}
