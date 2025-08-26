import std;

#include <cstdlib>

std::atomic<int> ClientCount{0};
const int MaxClient = 10;

void AddClient(std::memory_order order_inc, std::memory_order order_load)
{
    while (true)
    {
        std::this_thread::sleep_for(std::chrono::seconds(1));

        int Current = ClientCount.load(order_load);

        if (Current < MaxClient)
            ClientCount.fetch_add(1, order_inc);
    }
}

void ProcessClient(std::memory_order order_dec, std::memory_order order_load)
{
    while (true)
    {
        std::this_thread::sleep_for(std::chrono::seconds(2));

        int Current = ClientCount.load(order_load);
        if (Current > 0)
            ClientCount.fetch_sub(1, order_dec);
    }
}

int main()
{

    auto order_inc = std::memory_order_relaxed;
    auto order_dec = std::memory_order_relaxed;
    auto order_load1 = std::memory_order_relaxed;
    auto order_load2 = std::memory_order_relaxed;


    std::jthread Thread_1(AddClient, order_inc, order_load1);
    std::jthread Thread_2(ProcessClient, order_dec, order_load2);

    while (true)
    {
        std::system("cls");
        int Count = ClientCount.load(std::memory_order_seq_cst);
        std::cout << "Customers in the queue: " << Count << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return 0;
}