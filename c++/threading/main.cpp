#include <iostream>
#include <thread>
#include <chrono>

// A Test of threads


void slow1()
{
    long num = 2000000;
    for (int i = 0; i < num; i ++)
    {
        if (i % 100000 == 0 && i != 0)
        {
            std::cout << "slow1: " << i << std::endl;
        }
    }
}

void slow2()
{
    long num = 2000000;
    for (int i = 0; i < num; i ++)
    {
        if (i % 100000 == 0 && i != 0)
        {
            std::cout << "slow2: " << i << std::endl;
        }
    }
}

int main()
{

    auto start = std::chrono::steady_clock::now();

    slow1();

    slow2();

    auto end = std::chrono::steady_clock::now();

    // Calculate elapsed time
    auto duration = std::chrono::duration_cast<
        std::chrono::milliseconds
    >(end - start);

    std::cout << "Execution time: "
              << duration.count() << " ms\n";


    return 0;
}



// Threads

// int main()
// {
//     auto start = std::chrono::steady_clock::now();
//     std::thread t1(slow1);
//     std::thread t2(slow2);

//     auto end = std::chrono::steady_clock::now();

//     t1.join();
//     t2.join();

//     auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

//     std::cout << "threads finished: " << duration.count() << "m/s" << std::endl;


//     return 0;
// }