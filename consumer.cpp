// consumer.cpp
// A consumer program that retrieves random numbers from a shared buffer using semaphores for synchronization.
// Devon Morris

#include <iostream>
#include <thread>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>

const int bufferSize = 2;

struct sharedBuffer
{
    int buffer[bufferSize];   // Shared buffer to store data
    sem_t mutex, empty, full; // Semaphores for synchronization
};

int main()
{
    srand(time(nullptr)); // Random number generator

    // Open and map shared memory for the shared buffer
    int fd = shm_open("/shared_memory", O_RDWR, 0666);
    sharedBuffer *buffer = static_cast<sharedBuffer *>(mmap(NULL, sizeof(sharedBuffer), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0));

    auto consumer = [&]()
    {
        int item;
        while (true)
        {
            sem_wait(&buffer->full);  // Wait if the buffer is empty
            sem_wait(&buffer->mutex); // Get the mutex to access the buffer safely

            // Iterate through the buffer to find item to consume
            for (size_t i = 0; i < bufferSize; i++)
            {
                if (buffer->buffer[i] != 0)
                {
                    item = buffer->buffer[i];
                    buffer->buffer[i] = 0;
                    break;
                }
            }

            std::cout << "Consumed: " << item << std::endl;

            sem_post(&buffer->mutex); // Release the mutex
            sem_post(&buffer->empty); // Signal that an empty slot is available in the buffer

            sleep(rand() % 3); // Sleep for a random time otherwise it goes too fast
        }
    };

    std::thread consumerThread(consumer); // Create a consumer thread

    consumerThread.join(); // Wait for the consumer thread to finish

    return 0;
}
